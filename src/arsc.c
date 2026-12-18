/* SPDX-License-Identifier: GPL-3.0-only
 *
 * Copyright (C) 2013 Ni Hui <shuizhuyuanluo@126.com>
 * Copyright (C) 2017-2024 Luca Weiss <luca (at) z3ntu (dot) xyz>
 * Copyright (C) 2026 Davi Pires <davipiresalvesdacunha2@gmail.com>
 *
 * This file is part of APK-Thumbnailer, a C rewrite of
 * kde-thumbnailer-apk (https://github.com/z3ntu/kde-thumbnailer-apk).
 * It was translated/adapted from the original C++/Qt implementation
 * in 2026.
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "arsc.h"

#include "chunk.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
  uint32_t size;

  uint16_t mcc;
  uint16_t mnc;

  char language[2];
  char country[2];

  uint8_t orientation;
  uint8_t touchscreen;
  uint16_t density;

  uint8_t keyboard;
  uint8_t navigation;
  uint8_t input_flags;
  uint8_t input_pad0;

  uint16_t screen_width;
  uint16_t screen_height;

  uint16_t sdk_version;
  uint16_t minor_version;

  uint8_t screen_layout;
  uint8_t ui_mode;
  uint16_t smallest_screen_width_dp;

  uint16_t screen_width_dp;
  uint16_t screen_height_dp;

  char locale_script[4];
  char locale_variant[8];

  uint8_t screen_layout2;
  uint8_t color_mode;
  uint16_t screen_config_pad2;
} ResTable_config;

static uint32_t bytes_or(const char *bytes, size_t count) {
  uint32_t value = 0;
  for (size_t i = 0; i < count; ++i) {
    value |= (uint8_t)bytes[i];
  }
  return value;
}

static ResTable_config parse_config(BinaryReader *reader) {
  ResTable_config config = {0};

  config.size = read_u32(reader);

  config.mcc = read_u16(reader);
  config.mnc = read_u16(reader);

  read_raw(reader, config.language, sizeof(config.language));
  read_raw(reader, config.country, sizeof(config.country));

  config.orientation              = read_u8(reader);
  config.touchscreen              = read_u8(reader);
  config.density                  = read_u16(reader);
  config.keyboard                 = read_u8(reader);
  config.navigation               = read_u8(reader);
  config.input_flags              = read_u8(reader);
  config.input_pad0               = read_u8(reader);
  config.screen_width             = read_u16(reader);
  config.screen_height            = read_u16(reader);
  config.sdk_version              = read_u16(reader);
  config.minor_version            = read_u16(reader);
  config.screen_layout            = read_u8(reader);
  config.ui_mode                  = read_u8(reader);
  config.smallest_screen_width_dp = read_u16(reader);
  config.screen_width_dp          = read_u16(reader);
  config.screen_height_dp         = read_u16(reader);

  read_raw(reader, config.locale_script, sizeof(config.locale_script));
  read_raw(reader, config.locale_variant, sizeof(config.locale_variant));

  config.screen_layout2     = read_u8(reader);
  config.color_mode         = read_u8(reader);
  config.screen_config_pad2 = read_u16(reader);

  return config;
}

static int32_t config_score(const uint8_t *data, size_t size, size_t chunk_start, bool is_color) {
  size_t config_pos = chunk_start + RES_TABLE_TYPE_CONFIG_OFFSET;
  if (config_pos + sizeof(uint32_t) > size) {
    return 0;
  }

  BinaryReader reader = set_buffer(data, size);
  seek(&reader, config_pos);
  uint32_t config_size = read_u32(&reader);
  if (config_size < sizeof(uint32_t)) {
    config_size = sizeof(uint32_t);
  }
  if (config_size > size - config_pos) {
    config_size = size - config_pos;
  }

  BinaryReader config_reader = set_buffer(data + config_pos, config_size);
  ResTable_config config     = parse_config(&config_reader);
  int32_t score              = 0;

  uint32_t locale_mask = config.mcc | config.mnc |
                         bytes_or(config.language, sizeof(config.language)) |
                         bytes_or(config.country, sizeof(config.country)) |
                         bytes_or(config.locale_script, sizeof(config.locale_script)) |
                         bytes_or(config.locale_variant, sizeof(config.locale_variant));
  if (locale_mask != 0) {
    score += CONFIG_SCORE_LOCALE_PENALTY;
  }

  if (config.ui_mode != CONFIG_UI_MODE_NIGHT_ANY) {
    if ((config.ui_mode & CONFIG_UI_MODE_NIGHT_MASK) == CONFIG_UI_MODE_NIGHT_YES) {
      score += CONFIG_SCORE_NIGHT_PENALTY;
    }
    else {
      score += CONFIG_SCORE_UI_MODE_PENALTY;
    }
  }

  uint32_t screen_mask = config.orientation | config.touchscreen | config.keyboard |
                         config.navigation | config.input_flags | config.input_pad0 |
                         config.screen_width | config.screen_height | config.screen_layout |
                         config.smallest_screen_width_dp | config.screen_width_dp |
                         config.screen_height_dp | config.screen_layout2 | config.color_mode |
                         config.screen_config_pad2;
  if (screen_mask != 0) {
    score += CONFIG_SCORE_SCREEN_PENALTY;
  }

  if (is_color) {
    score -= config.sdk_version;
  }

  return score;
}

ArscTable parse_arsc_table(const uint8_t *data, size_t size) {
  BinaryReader reader = set_buffer(data, size);

  ArscTable table = {0};

  uint32_t pkgs_cap = 0;
  ArscPackage *pkg  = NULL;

  while (!at_end(&reader)) {
    size_t chunk_start     = reader.pos;
    ResChunk_header header = read_chunk_header(&reader);

    switch (header.type) {
      case RES_TABLE_TYPE: {
        pkgs_cap       = read_u32(&reader);
        table.packages = calloc(pkgs_cap, sizeof(ArscPackage));
        if (!table.packages) {
          return table;
        }

        break;
      }

      case RES_STRING_POOL_TYPE: {
        if (table.global_pool.count == 0) {
          table.global_pool = parse_string_pool(&reader, chunk_start);
        }

        goto next_chunk;
      }

      case RES_TABLE_PACKAGE_TYPE: {
        if (!table.packages || table.package_count >= pkgs_cap) {
          goto next_chunk;
        }

        pkg     = &table.packages[table.package_count++];
        pkg->id = read_u32(&reader);

        if (header.size >= RES_TABLE_PACKAGE_HEADER_MIN_SIZE) {
          seek(&reader, chunk_start + RES_TABLE_PACKAGE_TYPE_STRINGS_OFFSET);
          uint32_t type_strings_offset = read_u32(&reader);
          if (type_strings_offset != 0 && type_strings_offset + 8 <= header.size) {
            size_t pool_start = chunk_start + type_strings_offset;
            seek(&reader, pool_start + 8);
            pkg->type_pool = parse_string_pool(&reader, pool_start);
          }
        }

        skip_chunk_header_padding(&reader, chunk_start, header);
        break;
      }

      case RES_TABLE_TYPE_TYPE: {
        if (!pkg) {
          goto next_chunk;
        }

        ArscType *type = NULL;

        uint8_t type_id = read_u8(&reader);
        uint8_t flags   = read_u8(&reader);
        skip(&reader, 2);
        uint32_t entry_count   = read_u32(&reader);
        uint32_t entries_start = read_u32(&reader);

        bool is_sparse = (flags & 0x01) != 0;

        for (uint32_t i = 0; i < pkg->type_count; ++i) {
          if (pkg->types[i].type_id == type_id) {
            type = &pkg->types[i];
            break;
          }
        }

        if (!type) {
          if (pkg->type_count >= pkg->types_capacity) {
            size_t capacity = pkg->types_capacity ? pkg->types_capacity * 2 : 8;
            ArscType *types = realloc(pkg->types, capacity * sizeof(ArscType));
            if (!types) {
              goto next_chunk;
            }
            pkg->types          = types;
            pkg->types_capacity = capacity;
          }

          ResourceValue *entries = calloc(entry_count, sizeof(ResourceValue));
          int32_t *entry_scores  = malloc(entry_count * sizeof(int32_t));
          if (!entries || !entry_scores) {
            free(entries);
            free(entry_scores);
            goto next_chunk;
          }

          for (size_t j = 0; j < entry_count; ++j) {
            entry_scores[j] = INT32_MIN;
          }

          char *type_name = NULL;
          if (type_id > 0) {
            type_name = string_pool_get(pkg->type_pool, type_id - 1);
          }

          type               = &pkg->types[pkg->type_count++];
          type->type_id      = type_id;
          type->is_color     = type_name && strcmp(type_name, "color") == 0;
          type->entry_count  = entry_count;
          type->entries      = entries;
          type->entry_scores = entry_scores;
        }

        int32_t config_rank = config_score(data, size, chunk_start, type->is_color);

        for (size_t i = 0; i < entry_count; ++i) {
          seek(&reader, chunk_start + header.header_size + i * sizeof(uint32_t));

          uint32_t offset;
          uint32_t entry_index;

          if (is_sparse) {
            entry_index = read_u16(&reader);
            offset      = read_u16(&reader) * sizeof(uint32_t);
          }
          else {
            offset      = read_u32(&reader);
            entry_index = i;
          }

          if (offset == UINT32_MAX || (is_sparse && offset == 0xFFFF * sizeof(uint32_t))) {
            continue;
          }

          if (entry_index >= type->entry_count) {
            size_t tmp_count    = entry_index + 1;
            int32_t *tmp_scores = realloc(type->entry_scores, tmp_count * sizeof(int32_t));
            if (!tmp_scores) {
              continue;
            }
            type->entry_scores = tmp_scores;

            ResourceValue *tmp_entries = realloc(type->entries, tmp_count * sizeof(ResourceValue));
            if (!tmp_entries) {
              continue;
            }
            type->entries = tmp_entries;

            for (size_t j = type->entry_count; j < tmp_count; ++j) {
              type->entries[j].type         = TYPE_NULL;
              type->entries[j].raw          = 0;
              type->entries[j].data.integer = 0;
              type->entry_scores[j]         = INT32_MIN;
            }
            type->entry_count = tmp_count;
          }

          size_t entry_start = chunk_start + entries_start + offset;
          seek(&reader, entry_start);

          uint16_t config_size = read_u16(&reader);
          uint16_t entry_flags = read_u16(&reader);

          if (!(entry_flags & 0x0001)) {
            seek(&reader, entry_start + config_size);
            ResourceValue value = parse_resource_value(&reader, table.global_pool);
            if (config_rank >= type->entry_scores[entry_index]) {
              type->entries[entry_index]      = value;
              type->entry_scores[entry_index] = config_rank;
            }
          }
        }

        goto next_chunk;
      }

      next_chunk:
      default:
        skip_chunk(&reader, chunk_start, header);
        break;
    }
  }

  return table;
}

static ResourceValue resolve_framework_color(uint32_t id) {
  uint32_t argb = 0;
  bool found    = true;

  switch (id) {
    case ANDROID_COLOR_WHITE:
    case ANDROID_COLOR_BACKGROUND_LIGHT:
      argb = 0xFFFFFFFFu;
      break;

    case ANDROID_COLOR_BLACK:
    case ANDROID_COLOR_BACKGROUND_DARK:
      argb = 0xFF000000u;
      break;

    case ANDROID_COLOR_TRANSPARENT:
      argb = 0x00000000u;
      break;

    default:
      found = false;
      break;
  }

  ResourceValue value = {0};
  if (!found) {
    return value;
  }

  return parse_color_value(TYPE_INT_COLOR_ARGB8, argb);
}

ResourceValue arsc_table_resolve(const ArscTable table, uint32_t id, int depth) {
  ResourceValue val = {0};

  if (depth > 20) {
    return val;
  }

  uint8_t pkg_id       = (id >> 24) & 0xFF;
  uint8_t type_id      = (id >> 16) & 0xFF;
  uint16_t entry_index = id & 0xFFFF;

  if (pkg_id == FRAMEWORK_PACKAGE_ID) {
    return resolve_framework_color(id);
  }

  ArscPackage *pkg = NULL;
  for (size_t i = 0; i < table.package_count; ++i) {
    if (table.packages[i].id == pkg_id) {
      pkg = &table.packages[i];
      break;
    }
  }
  if (!pkg) {
    return val;
  }

  for (size_t i = 0; i < pkg->type_count; ++i) {
    if (pkg->types[i].type_id == type_id) {
      if (entry_index < pkg->types[i].entry_count) {
        val = pkg->types[i].entries[entry_index];

        if (val.type == TYPE_REFERENCE) {
          return arsc_table_resolve(table, val.raw, depth + 1);
        }
        return val;
      }
      break;
    }
  }

  return val;
}

void arsc_table_free(ArscTable *table) {
  if (!table)
    return;

  string_pool_free(&table->global_pool);

  for (size_t i = 0; i < table->package_count; ++i) {
    string_pool_free(&table->packages[i].type_pool);
    for (size_t j = 0; j < table->packages[i].type_count; ++j) {
      free(table->packages[i].types[j].entries);
      free(table->packages[i].types[j].entry_scores);
    }
    free(table->packages[i].types);
  }

  free(table->packages);
}
