//
// Copyright 2025 The Sparrow Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// ...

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
