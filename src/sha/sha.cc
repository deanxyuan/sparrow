//
// Copyright 2022 The Sparrow Authors.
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

#include "sparrow/sha.h"

#include "sha256.h"
#include "sha1.h"

namespace sparrow {

SHA256::SHA256()
    : ctx_(new sha256_context) {
    sha256_init(reinterpret_cast<sha256_context *>(ctx_));
}

SHA256::~SHA256() { delete reinterpret_cast<sha256_context *>(ctx_); }

SHA256 &SHA256::Write(const void *data, size_t len) {
    sha256_process(reinterpret_cast<sha256_context *>(ctx_), data, len);
    return *this;
}

void SHA256::Finalize(char hash[OUTPUT_SIZE]) {
    sha256_done(reinterpret_cast<sha256_context *>(ctx_), reinterpret_cast<uint8_t *>(hash));
}

std::string SHA256::Finalize() {
    std::string res(OUTPUT_SIZE, '\0');
    Finalize(const_cast<char *>(res.data()));
    return res;
}

SHA256 &SHA256::Reset() {
    sha256_init(reinterpret_cast<sha256_context *>(ctx_));
    return *this;
}

// -----------------------------------------------------------

SHA1::SHA1()
    : impl_(new ::SHA1) {}

SHA1::~SHA1() { delete reinterpret_cast<::SHA1 *>(impl_); }

SHA1 &SHA1::Write(const void *data, size_t len) {
    reinterpret_cast<::SHA1 *>(impl_)->Input(static_cast<const char *>(data), len);
    return *this;
}

void SHA1::Finalize(char hash[OUTPUT_SIZE]) {
    reinterpret_cast<::SHA1 *>(impl_)->Result(reinterpret_cast<unsigned int *>(hash));
}

std::string SHA1::Finalize() {
    std::string res(OUTPUT_SIZE, '\0');
    Finalize(const_cast<char *>(res.data()));
    return res;
}

SHA1 &SHA1::Reset() {
    reinterpret_cast<::SHA1 *>(impl_)->Reset();
    return *this;
}

} // namespace sparrow
