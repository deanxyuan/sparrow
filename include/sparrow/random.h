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

#ifndef SPARROW_RANDOM_H_
#define SPARROW_RANDOM_H_

#include <stddef.h>
#include <stdint.h>

#include <algorithm>
#include <chrono>
#include <random>
#include <string>

namespace sparrow {

namespace internal {

inline uint32_t MakeSeed() {
    std::random_device rd;
    uint64_t now =
        static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
    uint32_t a = static_cast<uint32_t>(now);
    uint32_t b = static_cast<uint32_t>(now >> 32);
    return rd() ^ a ^ b;
}

inline std::mt19937_64& Engine() {
    thread_local std::mt19937_64 engine(MakeSeed());
    return engine;
}

}  // namespace internal

inline int RandomInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(internal::Engine());
}

inline double RandomDouble(double min, double max) {
    std::uniform_real_distribution<double> dist(min, max);
    return dist(internal::Engine());
}

inline std::string RandomString(size_t length) {
    static const char kChars[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    std::uniform_int_distribution<size_t> dist(0, sizeof(kChars) - 2);
    std::string result(length, '\0');
    for (size_t i = 0; i < length; ++i) result[i] = kChars[dist(internal::Engine())];
    return result;
}

inline std::string RandomBytes(size_t length) {
    std::uniform_int_distribution<int> dist(0, 255);
    std::string result(length, '\0');
    for (size_t i = 0; i < length; ++i) result[i] = static_cast<char>(dist(internal::Engine()));
    return result;
}

template <typename Container>
inline void Shuffle(Container& container) {
    std::shuffle(container.begin(), container.end(), internal::Engine());
}

}  // namespace sparrow

#endif  // SPARROW_RANDOM_H_
