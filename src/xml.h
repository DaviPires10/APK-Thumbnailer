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

#ifndef XML_H
#define XML_H

#include "binary_reader.h"
#include "resource_value.h"
#include "string_pool.h"

#include <stddef.h>
#include <stdint.h>

typedef struct {
  struct ResStringPool_ref name;
  ResourceValue value;
} XmlAttribute;

typedef struct XmlElement {
  struct XmlElement *parent;

  struct ResStringPool_ref name;

  size_t attr_count;
  XmlAttribute *attributes;

  size_t child_count;
  size_t children_capacity;
  struct XmlElement **children;
} XmlElement;

XmlElement *xml_parse_element(BinaryReader *reader, StringPool pool);
void xml_free_element(XmlElement *elem);
XmlElement *xml_find_child(XmlElement *elem, StringPool pool, const char *name);
bool xml_element_has_name(XmlElement *elem, StringPool pool, const char *name);
XmlElement *xml_parse_document(const uint8_t *data, size_t size, StringPool *out_pool);

XmlAttribute *xml_find_attribute(XmlElement *elem, StringPool pool, const char *name);

#endif
