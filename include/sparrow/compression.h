//
// Copyright 2025 The Sparrow Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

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
