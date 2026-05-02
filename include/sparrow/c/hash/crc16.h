//
// Copyright 2023 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#ifndef SPARROW_C_HASH_CRC16_H_
#define SPARROW_C_HASH_CRC16_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>


uint16_t crc16(const void *buf, int32_t len, uint16_t init);

#ifdef __cplusplus
} /* end extern "C" */
#endif

#endif // SPARROW_C_HASH_CRC16_H_
