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

#ifndef SPARROW_RESULT_H_
#define SPARROW_RESULT_H_

#include <new>
#include <string>
#include <type_traits>
#include <utility>

namespace sparrow {

template <typename T, typename E = std::string>
class Result {
public:
    static Result Ok(const T& value) {
        Result r;
        r.ok_ = true;
        new (r.Ptr()) T(value);
        return r;
    }
    static Result Err(const E& error) {
        Result r;
        r.ok_ = false;
        new (r.Ptr()) E(error);
        return r;
    }

    Result(const Result& other) : ok_(other.ok_) {
        if (ok_) new (Ptr()) T(other.Value());
        else new (Ptr()) E(other.Error());
    }
    Result& operator=(const Result& other) {
        if (this == &other) return *this;
        Destroy();
        ok_ = other.ok_;
        if (ok_) new (Ptr()) T(other.Value());
        else new (Ptr()) E(other.Error());
        return *this;
    }

    ~Result() { Destroy(); }

    bool IsOk() const { return ok_; }
    bool IsErr() const { return !ok_; }

    const T& Value() const { return *static_cast<const T*>(Ptr()); }
    const E& Error() const { return *static_cast<const E*>(Ptr()); }

    const T* ValueOrNull() const { return ok_ ? &Value() : nullptr; }
    const E* ErrorOrNull() const { return ok_ ? nullptr : &Error(); }

    T ValueOr(const T& default_val) const { return ok_ ? Value() : default_val; }

    template <typename F>
    Result OrElse(F&& fn) const {
        if (ok_) return *this;
        return fn(Error());
    }

private:
    Result() = default;

    void* Ptr() { return &storage_; }
    const void* Ptr() const { return &storage_; }

    void Destroy() {
        if (ok_) static_cast<const T*>(Ptr())->~T();
        else static_cast<const E*>(Ptr())->~E();
    }

    using Storage = typename std::aligned_union<0, T, E>::type;
    Storage storage_;
    bool ok_;
};

}  // namespace sparrow

#endif  // SPARROW_RESULT_H_
