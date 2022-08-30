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

#include "sha/helper.h"
#include "sha/sha256.h"

namespace sparrow {

class SHA256Impl final {
public:
    SHA256Impl() { sha256_init(&ctx_); }
    ~SHA256Impl() {}
    SHA256Impl &Write(const void *data, size_t len) {
        sha256_process(&ctx_, data, len);
        return *this;
    }

    void Finalize(char hash[SHA256_DIGEST_SIZE]) {
        sha256_done(&ctx_, reinterpret_cast<uint8_t *>(hash));
    }

    SHA256Impl &Reset() {
        sha256_init(&ctx_);
        return *this;
    }

private:
    sha256_context ctx_;
};

// --------------------------------------------------------------

SHA256::SHA256()
    : impl_(new SHA256Impl) {}

SHA256::~SHA256() { delete impl_; }

SHA256 &SHA256::Write(const void *data, size_t len) {
    impl_->Write(data, len);
    return *this;
}

void SHA256::Finalize(char hash[OUTPUT_SIZE]) { impl_->Finalize(hash); }

SHA256 &SHA256::Reset() {
    impl_->Reset();
    return *this;
}

} // namespace sparrow
