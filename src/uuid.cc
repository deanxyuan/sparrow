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

#include "sparrow/uuid.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>

#if defined(_WIN32)
#include <objbase.h>
#pragma comment(lib, "ole32.lib")
#elif defined(__APPLE__)
#include <stdlib.h>  // arc4random_buf
#else
#include <fcntl.h>
#include <unistd.h>
#endif

namespace sparrow {

UUID::UUID() { std::memset(data_, 0, sizeof(data_)); }

UUID::UUID(const uint8_t data[16]) { std::memcpy(data_, data, 16); }

UUID UUID::Generate() {
    uint8_t data[16];

#if defined(_WIN32)
    ::GUID guid;
    if (FAILED(::CoCreateGuid(&guid))) {
        // Fallback: use random_device
        std::random_device rd;
        std::uniform_int_distribution<int> dist(0, 255);
        for (int i = 0; i < 16; ++i) data[i] = static_cast<uint8_t>(dist(rd));
    } else {
        std::memcpy(data, &guid, 16);
    }
#elif defined(__APPLE__)
    arc4random_buf(data, 16);
#else
    int fd = ::open("/dev/urandom", O_RDONLY);
    if (fd >= 0) {
        ssize_t n = ::read(fd, data, 16);
        ::close(fd);
        if (n != 16) {
            // Fallback
            std::random_device rd;
            std::uniform_int_distribution<int> dist(0, 255);
            for (int i = 0; i < 16; ++i) data[i] = static_cast<uint8_t>(dist(rd));
        }
    } else {
        std::random_device rd;
        std::uniform_int_distribution<int> dist(0, 255);
        for (int i = 0; i < 16; ++i) data[i] = static_cast<uint8_t>(dist(rd));
    }
#endif

    // Set version 4 (random)
    data[6] = (data[6] & 0x0f) | 0x40;
    // Set variant 1 (RFC 4122)
    data[8] = (data[8] & 0x3f) | 0x80;

    return UUID(data);
}

std::string UUID::ToString() const {
    char buf[37];
    std::snprintf(buf, sizeof(buf), "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
                  data_[0], data_[1], data_[2], data_[3], data_[4], data_[5], data_[6], data_[7],
                  data_[8], data_[9], data_[10], data_[11], data_[12], data_[13], data_[14], data_[15]);
    return std::string(buf);
}

UUID UUID::FromString(const std::string& str) {
    if (!IsValid(str)) return UUID();

    uint8_t data[16];
    const char* p = str.c_str();
    for (int i = 0; i < 16; ++i) {
        unsigned int byte;
        std::sscanf(p, "%2x", &byte);
        data[i] = static_cast<uint8_t>(byte);
        p += 2;
        if (i == 3 || i == 5 || i == 7 || i == 9) ++p;  // skip hyphens
    }
    return UUID(data);
}

bool UUID::IsValid(const std::string& str) {
    if (str.size() != 36) return false;
    for (size_t i = 0; i < 36; ++i) {
        if (i == 8 || i == 13 || i == 18 || i == 23) {
            if (str[i] != '-') return false;
        } else {
            char c = str[i];
            if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')))
                return false;
        }
    }
    return true;
}

bool UUID::operator==(const UUID& other) const {
    return std::memcmp(data_, other.data_, 16) == 0;
}

}  // namespace sparrow
