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

#ifndef SPARROW_SHA_H_
#define SPARROW_SHA_H_

#include <stddef.h>
#include <string>

namespace sparrow {

class SHA256 final {
public:
    static const int OUTPUT_SIZE = 32;

    SHA256();
    ~SHA256();

    SHA256(const SHA256 &) = delete;
    SHA256 &operator=(const SHA256 &) = delete;

    SHA256 &Write(const void *data, size_t len);

    void Finalize(char hash[OUTPUT_SIZE]);
    std::string Finalize();

    SHA256 &Reset();

private:
    void *ctx_;
};

class SHA1 final {
public:
    static const int OUTPUT_SIZE = 20;

    SHA1();
    ~SHA1();

    SHA1(const SHA1 &) = delete;
    SHA1 &operator=(const SHA1 &) = delete;

    SHA1 &Write(const void *data, size_t len);

    void Finalize(char hash[OUTPUT_SIZE]);
    std::string Finalize();

    SHA1 &Reset();

private:
    void *impl_;
};

} // namespace sparrow

#endif // SPARROW_SHA_H_
