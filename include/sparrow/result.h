//
// Copyright 2025 The Sparrow Authors.
// ...

#ifndef SPARROW_RESULT_H_
#define SPARROW_RESULT_H_

#include <string>
#include <utility>

namespace sparrow {

template <typename T, typename E = std::string>
class Result {
public:
    static Result Ok(const T& value) { return Result(value, true); }
    static Result Err(const E& error) { return Result(error, false); }

    bool IsOk() const { return ok_; }
    bool IsErr() const { return !ok_; }

    const T& Value() const { return value_; }
    const E& Error() const { return error_; }

    T ValueOr(const T& default_val) const { return ok_ ? value_ : default_val; }

    template <typename F>
    Result OrElse(F&& fn) const {
        if (ok_) return *this;
        return fn(error_);
    }

private:
    Result(const T& value, bool ok) : value_(value), ok_(ok) {}
    Result(const E& error, bool ok) : error_(error), ok_(ok) {}

    T value_{};
    E error_{};
    bool ok_;
};

}  // namespace sparrow

#endif  // SPARROW_RESULT_H_
