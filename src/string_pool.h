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

#ifndef STRING_POOL_H
#define STRING_POOL_H

#include "binary_reader.h"

typedef struct {
  char **strings;
  size_t count;
  size_t capacity;

  uint32_t *hash_table;
  size_t table_capacity;
} StringPool;

struct ResStringPool_ref {
  uint32_t index;
};

StringPool parse_string_pool(BinaryReader *reader, size_t chunk_start);
void string_pool_append(StringPool *pool, const char *str);
char *string_pool_get(StringPool pool, size_t index);
uint32_t string_pool_get_index(StringPool pool, const char *str);
void string_pool_get_indices_batch(StringPool pool,
                                   const char **strings,
                                   size_t count,
                                   uint32_t *out_indices);
void string_pool_free(StringPool *pool);

#endif
