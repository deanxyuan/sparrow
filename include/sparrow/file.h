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

#ifndef SPARROW_FILE_H_
#define SPARROW_FILE_H_

#include <stdint.h>

#include <memory>
#include <string>

namespace sparrow {

#ifdef _WIN32
using Handle = void *;
#else
using Handle = int;
#endif

namespace Option {
constexpr int READ_ONLY     = 1;
constexpr int WRITE_ONLY    = 1 << 1;
constexpr int READ_WRITE    = 1 << 2;
constexpr int CREATE        = 1 << 3;
constexpr int TRUNCATE      = 1 << 4;
constexpr int OPEN_EXISTING = 1 << 5;
}; // namespace Option

enum Where : int { BEGIN, CURRENT, END };

Handle NewFile(const std::string &path, int option, bool share_read);
int32_t Read(Handle fd, void *buff, int32_t size, int64_t offset);
int32_t Read(Handle fd, void *buff, int32_t size);

int32_t Write(Handle fd, const void *buff, int32_t size, int64_t offset);
int32_t Write(Handle fd, const void *buff, int32_t size);
bool Close(Handle fd);

int64_t GetPosition(Handle fd);
bool SetPosition(Handle fd, int64_t offset, Where where);

// allocate file space
bool ReserveFileSpace(Handle fd, int64_t length);
bool ReserveFileSpace(Handle fd, int64_t offset, int64_t length);

// after calling this function
// the file pointer position maybe changed on unix systems
int64_t GetFileSize(Handle fd);

// truncate file
bool ResizeFile(Handle fd, int64_t size);

constexpr Handle INVALID_FILE_DESCRIPTOR = (Handle)-1;

#define IsValidFileHandle(fd) (fd != INVALID_FILE_DESCRIPTOR)

int64_t GetFileSize(const std::string &p);
bool DeleteFile(const std::string &p);
bool FileExists(const std::string &p);
bool RenameFile(const std::string &src, const std::string &target);
bool CreateDirectory(const std::string &dir);
bool DeleteDirectory(const std::string &dir);

// ------------------------

class BinaryFile final {

public:
    BinaryFile();
    ~BinaryFile();

    inline bool Init(const std::string &name) {
        return Init(name, Option::READ_WRITE | Option::CREATE | Option::TRUNCATE, true);
    }

    /**
     * @brief create or open a file
     * @param name file path
     * @param option create or open flags
     * @param share_read open or create as shared read mode
     *
     */
    bool Init(const std::string &name, int option, bool share_read);

    inline bool IsGood() const { return IsValidFileHandle(fd_); }

    int32_t Read(void *buff, int32_t size);
    int32_t Read(void *buff, int32_t size, int64_t offset);
    int32_t Write(const void *buff, int32_t size);
    int32_t Write(const void *buff, int32_t size, int64_t offset);

    int64_t GetPosition();
    bool SetPosition(int64_t offset, Where where);

    bool Reserve(int64_t length);

    /* Close the file if it is opened */
    void Close();

private:
    Handle fd_;
};

template <typename T>
class FileHandleGuard {
public:
    explicit FileHandleGuard(T fd)
        : fd_(fd) {}

    ~FileHandleGuard() { ::sparrow::Close(fd_); }

    FileHandleGuard(const FileHandleGuard &) = delete;

    FileHandleGuard &operator=(const FileHandleGuard &) = delete;

    T get() const { return fd_; }
    operator T() { return fd_; }

private:
    T fd_;
};
using FileDescriptor = FileHandleGuard<::sparrow::Handle>;
} // namespace sparrow

#endif // SPARROW_FILE_H_
