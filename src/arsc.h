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

typedef struct {
  uint32_t type_id;

  ResourceValue *entries;
  size_t entry_count;
} ArscType;

typedef struct {
  uint8_t id;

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
