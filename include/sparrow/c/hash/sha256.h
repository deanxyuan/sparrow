//
// Copyright 2023 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#ifndef SPARROW_C_HASH_SHA256_H_
#define SPARROW_C_HASH_SHA256_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>


#define SHA256_DIGEST_SIZE 32

struct sha256_ctx {
    uint32_t H[8];
    uint64_t Count;
    uint8_t Buffer[64];
};
/**
 * @brief Allocate the sha256_ctx object and initialize it
 *
 * @return sha256_ctx object pointer, needs to be released
 *         by call sha256_done/sha256_free
 *
 */
void sha256_init(struct sha256_ctx *ctx);

void sha256_process(struct sha256_ctx *ctx, const void *data, size_t size);

/**
 * @brief Obtain the final sha256 result
 *
 * @param ctx sha256 context
 * @param digest 32-byte array for storing sha256 results
 *
 * @note the ctx pointer will be released and must not be reused.
 */
uint8_t *sha256_done(struct sha256_ctx *ctx, uint8_t *digest);

#ifdef __cplusplus
} /* end extern "C" */
#endif

#endif // SPARROW_C_HASH_SHA256_H_
