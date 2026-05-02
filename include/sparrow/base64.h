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
//

#ifndef SPARROW_BASE64_H_
#define SPARROW_BASE64_H_

#include <string>
#include "sparrow/impl/base64.h"
#include "sparrow/impl/types.h"
#include "sparrow/common.h"

namespace sparrow {

inline std::string Base64Encode(const void* data, int length) {
    FlexibleArray* arr = nullptr;
    ::Base64Encode(data, length, &arr);
    return FlexibleArrayHelper(arr).to_string();
}

inline std::string Base64Encode(const std::string& input) {
    return Base64Encode(input.data(), static_cast<int>(input.size()));
}

inline std::string Base64Decode(const void* data, int length) {
    FlexibleArray* arr = nullptr;
    int ret = ::Base64Decode(data, length, &arr);
    if (ret != 0) return std::string();
    return FlexibleArrayHelper(arr).to_string();
}

inline std::string Base64Decode(const std::string& input) {
    return Base64Decode(input.data(), static_cast<int>(input.size()));
}

inline std::string Base64UrlEncode(const void* data, int length, Base64UrlEncodePolicy policy) {
    FlexibleArray* arr = nullptr;
    ::Base64UrlEncode(data, length, policy, &arr);
    return FlexibleArrayHelper(arr).to_string();
}

inline std::string Base64UrlEncode(const std::string& input,
                                    Base64UrlEncodePolicy policy = INCLUDE_PADDING) {
    return Base64UrlEncode(input.data(), static_cast<int>(input.size()), policy);
}

inline std::string Base64UrlDecode(const void* data, int length, Base64UrlDecodePolicy policy) {
    FlexibleArray* arr = nullptr;
    int ret = ::Base64UrlDecode(data, length, policy, &arr);
    if (ret != 0) return std::string();
    return FlexibleArrayHelper(arr).to_string();
}

inline std::string Base64UrlDecode(const std::string& input,
                                    Base64UrlDecodePolicy policy = REQUIRE_PADDING) {
    return Base64UrlDecode(input.data(), static_cast<int>(input.size()), policy);
}

}  // namespace sparrow

#endif  // SPARROW_BASE64_H_
