//
// Copyright 2023 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#ifndef SPARROW_C_HASH_CRC32_H_
#define SPARROW_C_HASH_CRC32_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>


uint32_t crc32(const void *buf, int32_t len, uint32_t init);

#ifdef __cplusplus
} /* end extern "C" */
#endif

#endif // SPARROW_C_HASH_CRC32_H_
