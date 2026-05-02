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

#ifndef SPARROW_ENUM_REFLECT_H_
#define SPARROW_ENUM_REFLECT_H_

#include <string>
#include <vector>

#define SPARROW_ENUM1(Name, v1) \
    enum class Name { __Invalid_##Name = 0, v1 }; \
    inline const char* Name##ToString(Name v) { \
        switch(v) { case Name::v1: return #v1; default: return "?"; } \
    } \
    inline Name StringTo##Name(const std::string& s) { \
        if(s == #v1) return Name::v1; return static_cast<Name>(0); \
    } \
    inline std::vector<Name> Name##Values() { return {Name::v1}; } \
    inline size_t Name##Count() { return 1; }

#define SPARROW_ENUM2(Name, v1, v2) \
    enum class Name { __Invalid_##Name = 0, v1, v2 }; \
    inline const char* Name##ToString(Name v) { \
        switch(v) { case Name::v1: return #v1; case Name::v2: return #v2; default: return "?"; } \
    } \
    inline Name StringTo##Name(const std::string& s) { \
        if(s == #v1) return Name::v1; else if(s == #v2) return Name::v2; \
        return static_cast<Name>(0); \
    } \
    inline std::vector<Name> Name##Values() { return {Name::v1, Name::v2}; } \
    inline size_t Name##Count() { return 2; }

#define SPARROW_ENUM3(Name, v1, v2, v3) \
    enum class Name { __Invalid_##Name = 0, v1, v2, v3 }; \
    inline const char* Name##ToString(Name v) { \
        switch(v) { case Name::v1: return #v1; case Name::v2: return #v2; \
        case Name::v3: return #v3; default: return "?"; } \
    } \
    inline Name StringTo##Name(const std::string& s) { \
        if(s == #v1) return Name::v1; else if(s == #v2) return Name::v2; \
        else if(s == #v3) return Name::v3; return static_cast<Name>(0); \
    } \
    inline std::vector<Name> Name##Values() { return {Name::v1, Name::v2, Name::v3}; } \
    inline size_t Name##Count() { return 3; }

#define SPARROW_ENUM4(Name, v1, v2, v3, v4) \
    enum class Name { __Invalid_##Name = 0, v1, v2, v3, v4 }; \
    inline const char* Name##ToString(Name v) { \
        switch(v) { case Name::v1: return #v1; case Name::v2: return #v2; \
        case Name::v3: return #v3; case Name::v4: return #v4; default: return "?"; } \
    } \
    inline Name StringTo##Name(const std::string& s) { \
        if(s == #v1) return Name::v1; else if(s == #v2) return Name::v2; \
        else if(s == #v3) return Name::v3; else if(s == #v4) return Name::v4; \
        return static_cast<Name>(0); \
    } \
    inline std::vector<Name> Name##Values() { \
        return {Name::v1, Name::v2, Name::v3, Name::v4}; \
    } \
    inline size_t Name##Count() { return 4; }

#define SPARROW_ENUM5(Name, v1, v2, v3, v4, v5) \
    enum class Name { __Invalid_##Name = 0, v1, v2, v3, v4, v5 }; \
    inline const char* Name##ToString(Name v) { \
        switch(v) { case Name::v1: return #v1; case Name::v2: return #v2; \
        case Name::v3: return #v3; case Name::v4: return #v4; \
        case Name::v5: return #v5; default: return "?"; } \
    } \
    inline Name StringTo##Name(const std::string& s) { \
        if(s == #v1) return Name::v1; else if(s == #v2) return Name::v2; \
        else if(s == #v3) return Name::v3; else if(s == #v4) return Name::v4; \
        else if(s == #v5) return Name::v5; return static_cast<Name>(0); \
    } \
    inline std::vector<Name> Name##Values() { \
        return {Name::v1, Name::v2, Name::v3, Name::v4, Name::v5}; \
    } \
    inline size_t Name##Count() { return 5; }

#endif  // SPARROW_ENUM_REFLECT_H_
