//
// Copyright 2023 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#ifndef SPARROW_HASH_H_
#define SPARROW_HASH_H_

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <array>
#include <string>

#include "sparrow/c/hash/crc16.h"
#include "sparrow/c/hash/crc32.h"
#include "sparrow/c/hash/md5.h"
#include "sparrow/c/hash/murmur_hash.h"
#include "sparrow/c/hash/sha1.h"
#include "sparrow/c/hash/sha256.h"

namespace sp {

// ---- MurmurHash (convenience overloads) ----

inline uint32_t hash32(const void *key, int32_t len, uint32_t seed = 0) {
    return murmur_hash_32(key, len, seed);
}
inline uint32_t hash32(const std::string &s, uint32_t seed = 0) {
    return murmur_hash_32(s.data(), static_cast<int32_t>(s.size()), seed);
}
template <size_t SIZE>
inline uint32_t hash32(const char (&buff)[SIZE], uint32_t seed = 0) {
    return murmur_hash_32(&buff[0], SIZE, seed);
}
template <size_t SIZE>
inline uint32_t hash32(const std::array<char, SIZE> &buff, uint32_t seed = 0) {
    return murmur_hash_32(buff.data(), SIZE, seed);
}

inline uint64_t hash64(const void *key, int32_t len, uint64_t seed = 0) {
    return murmur_hash_64(key, len, seed);
}
inline uint64_t hash64(const std::string &s, uint64_t seed = 0) {
    return murmur_hash_64(s.data(), static_cast<int32_t>(s.size()), seed);
}

// ---- CRC ----

inline uint16_t Crc16(const void *data, int32_t len, uint16_t init = 0) {
    return crc16(data, len, init);
}
inline uint32_t Crc32(const void *data, int32_t len, uint32_t init = 0) {
    return crc32(data, len, init);
}

// ---- MD5 ----

class MD5 {
public:
    MD5() { md5_init_ctx(&ctx_); }

    void Update(const void *data, size_t len) {
        md5_process_bytes(&ctx_, data, len);
    }

    void Finish(unsigned char digest[MD5_DIGEST_SIZE]) {
        md5_finish_ctx(&ctx_, digest);
    }

    static constexpr size_t DigestSize() { return MD5_DIGEST_SIZE; }

    static void Compute(const void *data, size_t len,
                        unsigned char digest[MD5_DIGEST_SIZE]) {
        MD5 h;
        h.Update(data, len);
        h.Finish(digest);
    }

private:
    struct md5_ctx ctx_;
};

// ---- SHA1 ----

class SHA1 {
public:
    SHA1() { sha1_init_ctx(&ctx_); }

    void Update(const void *data, size_t len) {
        sha1_process_bytes(&ctx_, data, len);
    }

    void Finish(unsigned char digest[SHA1_DIGEST_SIZE]) {
        sha1_finish_ctx(&ctx_, digest);
    }

    static constexpr size_t DigestSize() { return SHA1_DIGEST_SIZE; }

    static void Compute(const void *data, size_t len,
                        unsigned char digest[SHA1_DIGEST_SIZE]) {
        SHA1 h;
        h.Update(data, len);
        h.Finish(digest);
    }

private:
    struct sha1_ctx ctx_;
};

// ---- SHA256 ----

class SHA256 {
public:
    SHA256() { sha256_init(&ctx_); }

    void Update(const void *data, size_t len) {
        sha256_process(&ctx_, data, len);
    }

    void Finish(unsigned char digest[SHA256_DIGEST_SIZE]) {
        sha256_done(&ctx_, digest);
    }

    static constexpr size_t DigestSize() { return SHA256_DIGEST_SIZE; }

    static void Compute(const void *data, size_t len,
                        unsigned char digest[SHA256_DIGEST_SIZE]) {
        SHA256 h;
        h.Update(data, len);
        h.Finish(digest);
    }

private:
    struct sha256_ctx ctx_;
};

}  // namespace sp

#endif  // SPARROW_HASH_H_
