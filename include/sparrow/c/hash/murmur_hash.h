//
// Copyright 2022 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#ifndef SPARROW_C_HASH_MURMUR_HASH_H_
#define SPARROW_C_HASH_MURMUR_HASH_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>


/* compute the hash of key (length len) */
uint32_t murmur_hash_32(const void *key, int len, uint32_t seed);
uint64_t murmur_hash_64(const void *key, int len, uint64_t seed);

#ifdef __cplusplus
} /* end extern "C" */
#endif

#endif /* SPARROW_C_HASH_MURMUR_HASH_H_ */
