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

#ifndef SPARROW_UUID_H_
#define SPARROW_UUID_H_

#include <stdint.h>
#include <string>

namespace sparrow {

class UUID {
public:
    UUID();

    // Generate a random (v4) UUID.
    static UUID Generate();

    // Format as "xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx".
    std::string ToString() const;

    // Parse from canonical format. Returns UUID with all zeros on failure.
    static UUID FromString(const std::string& str);

    // Check if a string is a valid UUID format (case-insensitive).
    static bool IsValid(const std::string& str);

    bool operator==(const UUID& other) const;
    bool operator!=(const UUID& other) const { return !(*this == other); }

    const uint8_t* Data() const { return data_; }

private:
    explicit UUID(const uint8_t data[16]);
    uint8_t data_[16];
};

}  // namespace sparrow

#endif  // SPARROW_UUID_H_
