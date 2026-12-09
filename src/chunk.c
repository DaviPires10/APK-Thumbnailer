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

#include "chunk.h"

ResChunk_header read_chunk_header(BinaryReader *reader) {
  ResChunk_header header;
  header.type        = read_u16(reader);
  header.header_size = read_u16(reader);
  header.size        = read_u32(reader);
  return header;
}

void skip_chunk(BinaryReader *reader, size_t chunk_start_pos, ResChunk_header header) {
  seek(reader, chunk_start_pos);
  skip(reader, header.size);
}

void skip_chunk_header_padding(BinaryReader *reader,
                               size_t chunk_start_pos,
                               ResChunk_header header) {
  seek(reader, chunk_start_pos);
  skip(reader, header.header_size);
}
