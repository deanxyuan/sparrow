//
// Copyright 2023 The Sparrow Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// ...

#ifndef SPARROW_COMMON_H_
#define SPARROW_COMMON_H_

#include <string>

#include "sparrow/c/types.h"
#include "sparrow/c/file.h"

namespace sparrow {

class Buffer final {
public:
    Buffer(struct sp_buffer_t *p) : impl_(p) {}

    ~Buffer() {
        if (impl_) sp_buffer_free(impl_);
    }

    Buffer(const Buffer &) = delete;
    Buffer &operator=(const Buffer &) = delete;

    std::string to_string() const {
        if (impl_) return std::string(impl_->data, impl_->length);
        return std::string();
    }

    operator std::string() const { return to_string(); }

private:
    struct sp_buffer_t *impl_;
};

class FileHandleGuard final {
public:
    explicit FileHandleGuard(sp_handle_t fd) : fd_(fd) {}
    ~FileHandleGuard() { spf_close(fd_); }
    FileHandleGuard(const FileHandleGuard &) = delete;
    FileHandleGuard &operator=(const FileHandleGuard &) = delete;
    sp_handle_t get() const { return fd_; }
    operator sp_handle_t() { return fd_; }

private:
    sp_handle_t fd_;
};

} // namespace sparrow

#endif // SPARROW_COMMON_H_
