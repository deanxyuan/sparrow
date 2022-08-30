// Copyright (c) 2011 The LevelDB Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file. See the AUTHORS file for names of contributors.
//
// Simple hash function used for internal data structures

#ifndef SPARROW_HASH_LEVELDB_HASH_H_
#define SPARROW_HASH_LEVELDB_HASH_H_

#include <stddef.h>
#include <stdint.h>

namespace sparrow {

uint32_t leveldb_hash(const char *data, size_t n, uint32_t seed);

} // namespace sparrow

#endif // SPARROW_HASH_LEVELDB_HASH_H_
