//
// Copyright 2022 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#ifndef SPARROW_FS_H_
#define SPARROW_FS_H_

#include <string>

#include "sparrow/c/file.h"

namespace sparrow {
namespace fs {
constexpr int READ_ONLY = FS_READ_ONLY;
constexpr int WRITE_ONLY = FS_WRITE_ONLY;
constexpr int READ_WRITE = FS_READ_WRITE;
constexpr int CREATE = FS_CREATE;
constexpr int TRUNCATE = FS_TRUNCATE;
constexpr int OPEN_EXISTING = FS_OPEN_EXISTING;
}; // namespace fs

// ------------------------
// Base class for file operations
class BaseFile final {

public:
    BaseFile();
    ~BaseFile();

    bool Init(const std::string &name);

    /**
     * @brief create or open a file
     * @param name file path
     * @param option create or open flags
     * @param share_read open or create as shared read mode
     *
     */
    bool Init(const std::string &name, int option, bool share_read);

    inline bool IsValid() const { return IsValidFileHandle(fd_); }

    int32_t Read(void *buff, int32_t size);
    int32_t Read(void *buff, int32_t size, int64_t offset);
    int32_t Write(const void *buff, int32_t size);
    int32_t Write(const void *buff, int32_t size, int64_t offset);

    int64_t GetPosition();
    bool SetPosition(int64_t offset, api::where where);

    bool Reserve(int64_t length);

    /* Close the file if it is opened */
    void Reset();

private:
    api::Handle fd_;
};
} // namespace sparrow

#endif // SPARROW_FS_H_
