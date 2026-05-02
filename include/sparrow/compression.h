//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#ifndef SPARROW_COMPRESSION_H_
#define SPARROW_COMPRESSION_H_

#include <string>

namespace sparrow {

std::string GzipCompress(const void* data, size_t length, int level = 6);
std::string GzipDecompress(const void* data, size_t length);

inline std::string GzipCompress(const std::string& input, int level = 6) {
    return GzipCompress(input.data(), input.size(), level);
}
inline std::string GzipDecompress(const std::string& input) {
    return GzipDecompress(input.data(), input.size());
}

std::string ZlibCompress(const void* data, size_t length, int level = 6);
std::string ZlibDecompress(const void* data, size_t length);

inline std::string ZlibCompress(const std::string& input, int level = 6) {
    return ZlibCompress(input.data(), input.size(), level);
}
inline std::string ZlibDecompress(const std::string& input) {
    return ZlibDecompress(input.data(), input.size());
}

}  // namespace sparrow

#endif  // SPARROW_COMPRESSION_H_
