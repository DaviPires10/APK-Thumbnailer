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

#ifndef ARSC_H
#define ARSC_H

#include "resource_value.h"
#include "string_pool.h"

// ResTable_config constants
enum {
  CONFIG_UI_MODE_TYPE_MASK       = 0x0F,
  CONFIG_UI_MODE_TYPE_NORMAL     = 0x00,
  CONFIG_UI_MODE_TYPE_DESK       = 0x02,
  CONFIG_UI_MODE_TYPE_CAR        = 0x03,
  CONFIG_UI_MODE_TYPE_TELEVISION = 0x04,
  CONFIG_UI_MODE_TYPE_APPLIANCE  = 0x05,
  CONFIG_UI_MODE_TYPE_WATCH      = 0x06,
  CONFIG_UI_MODE_TYPE_VR_HEADSET = 0x07,

  CONFIG_UI_MODE_NIGHT_MASK = 0x30,
  CONFIG_UI_MODE_NIGHT_ANY  = 0x00,
  CONFIG_UI_MODE_NIGHT_NO   = 0x10,
  CONFIG_UI_MODE_NIGHT_YES  = 0x20,
};

enum {
  CONFIG_SCORE_LOCALE_PENALTY  = -1000,
  CONFIG_SCORE_NIGHT_PENALTY   = -500,
  CONFIG_SCORE_SCREEN_PENALTY  = -200,
  CONFIG_SCORE_UI_MODE_PENALTY = -100,
};

// ResTable_package constants
enum {
  RES_TABLE_PACKAGE_HEADER_MIN_SIZE     = 272,
  RES_TABLE_PACKAGE_TYPE_STRINGS_OFFSET = 268,
};

// ResTable_type constants
enum {
  RES_TABLE_TYPE_CONFIG_OFFSET = 20,
};

// Framework resource constants
enum {
  FRAMEWORK_PACKAGE_ID           = 0x01,
  ANDROID_COLOR_WHITE            = 0x0106000b,
  ANDROID_COLOR_BLACK            = 0x0106000c,
  ANDROID_COLOR_TRANSPARENT      = 0x0106000d,
  ANDROID_COLOR_BACKGROUND_DARK  = 0x0106000e,
  ANDROID_COLOR_BACKGROUND_LIGHT = 0x0106000f,
};

typedef struct {
  uint32_t type_id;
  bool is_color;

  ResourceValue *entries;
  int32_t *entry_scores;
  size_t entry_count;
} ArscType;

typedef struct {
  uint8_t id;

  StringPool type_pool;
  ArscType *types;
  size_t type_count;
  size_t types_capacity;
} ArscPackage;

typedef struct {
  StringPool global_pool;

  ArscPackage *packages;
  size_t package_count;
} ArscTable;

ArscTable parse_arsc_table(const uint8_t *data, size_t size);

ResourceValue arsc_table_resolve(ArscTable table, uint32_t id, int depth);

void arsc_table_free(ArscTable *table);

#endif
