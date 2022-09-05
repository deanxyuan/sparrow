/*
 * Copyright (c) 2018—2020 MIDU.Co.Ltd. All rights reserved.
 *
 * Description:  file operation unit
 *
 */

#include "sparrow/file.h"

#include "src/os/platform.h"

namespace sparrow {

#ifdef _WIN32
Handle NewFile(const std::string &path, int option, bool share_read) {
    DWORD dwDesiredAccess = 0;
    if (option & Option::READ_ONLY) {
        dwDesiredAccess = GENERIC_READ;
    } else if (option & Option::WRITE_ONLY) {
        dwDesiredAccess = GENERIC_WRITE;
    } else if (option & Option::READ_WRITE) {
        dwDesiredAccess = GENERIC_READ | GENERIC_WRITE;
    }

    DWORD dwCreationDisposition = 0;
    if (option & Option::CREATE) {
        dwCreationDisposition = OPEN_ALWAYS;
    } else if (option & Option::TRUNCATE) {
        dwCreationDisposition = TRUNCATE_EXISTING;
    } else {
        dwCreationDisposition = OPEN_EXISTING;
    }
    return CreateFileA(path.c_str(), dwDesiredAccess, share_read ? FILE_SHARE_READ : 0, NULL,
                       dwCreationDisposition, FILE_ATTRIBUTE_NORMAL, NULL);
}

int32_t Read(Handle fd, void *buf, int32_t size) {
    DWORD numberOfBytesRead = 0;
    if (!::ReadFile(fd, buf, size, &numberOfBytesRead, NULL) && numberOfBytesRead == 0) {
        return -1;
    }
    return static_cast<int32_t>(numberOfBytesRead);
}
int32_t Write(Handle fd, const void *buf, int32_t size) {
    DWORD NumberOfBytesWritten = 0;
    if (!::WriteFile(fd, buf, size, &NumberOfBytesWritten, NULL) && NumberOfBytesWritten == 0) {
        return -1;
    }
    return static_cast<int32_t>(NumberOfBytesWritten);
}
bool Close(Handle fd) { return ::CloseHandle(fd) != FALSE; }

int64_t GetPosition(Handle fd) {
    LARGE_INTEGER distanceToMove = {0};
    LARGE_INTEGER newFilePointer = {0};
    if (::SetFilePointerEx(fd, distanceToMove, &newFilePointer, FILE_END)) {
        return static_cast<int64_t>(newFilePointer.QuadPart);
    }
    return -1;
}

bool SetPosition(Handle fd, int64_t offset, Where where) {
    DWORD dwMoveMethod = 0;
    switch (where) {
    case Where::BEGIN:
        dwMoveMethod = FILE_BEGIN;
        break;
    case Where::CURRENT:
        dwMoveMethod = FILE_CURRENT;
        break;
    default:
        dwMoveMethod = FILE_END;
        break;
    }
    LARGE_INTEGER distanceToMove;
    distanceToMove.QuadPart = offset;
    if (::SetFilePointerEx(fd, distanceToMove, NULL, dwMoveMethod)) {
        return true;
    }
    return false;
}

bool ReserveFileSpace(Handle fd, int64_t length) {
    LARGE_INTEGER distance;
    distance.QuadPart = length;
    return (::SetFilePointerEx(fd, distance, NULL, FILE_BEGIN) != FALSE &&
            ::SetEndOfFile(fd) != FALSE);
}

bool ReserveFileSpace(Handle fd, int64_t offset, int64_t length) {
    LARGE_INTEGER distance;
    distance.QuadPart = offset + length;
    return (::SetFilePointerEx(fd, distance, NULL, FILE_BEGIN) != FALSE &&
            ::SetEndOfFile(fd) != FALSE);
}

int64_t GetFileSize(Handle fd) {
    LARGE_INTEGER file_size = {0};
    if (GetFileSizeEx(fd, &file_size)) {
        return static_cast<int64_t>(file_size.QuadPart);
    }
    return -1;
}

int64_t GetFileSize(const std::string &p) {
    WIN32_FILE_ATTRIBUTE_DATA fad;
    if (!GetFileAttributesExA(p.c_str(), GetFileExInfoStandard, &fad)) {
        return static_cast<int64_t>(-1);
    }
    if ((fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        return static_cast<int64_t>(-1);
    }
    return (static_cast<int64_t>(fad.nFileSizeHigh) << (sizeof(fad.nFileSizeLow) * 8)) +
           fad.nFileSizeLow;
}

bool ResizeFile(Handle fd, int64_t size) { return ReserveFileSpace(fd, size); }

#else

Handle NewFile(const std::string &path, int option, bool share_read) {
    int flags = 0;

    if (option & Option::READ_ONLY) {
        flags |= O_RDONLY;
    } else if (option & Option::WRITE_ONLY) {
        flags |= O_WRONLY;
    } else if (option & Option::READ_WRITE) {
        flags |= O_RDWR;
    }

    if (option & Option::CREATE) {
        flags |= O_CREAT;
    } else if (option & Option::TRUNCATE) {
        flags |= O_TRUNC;
    }

    int prms = 0;
    if (share_read) {
        prms = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;
    } else {
        prms = S_IRUSR | S_IWUSR;
    }
    return open(path.c_str(), flags, prms);
}

int32_t Read(Handle fd, void *buf, int32_t size) {
    return static_cast<int32_t>(::read(fd, buf, size));
}
int32_t Write(Handle fd, const void *buf, int32_t size) {
    return static_cast<int32_t>(::write(fd, buf, size));
}

bool Close(Handle fd) { return ::close(fd) == 0; }
int64_t GetPosition(Handle fd) { return static_cast<int64_t>(::lseek(fd, 0, SEEK_CUR)); }

bool SetPosition(Handle fd, int64_t offset, int32_t where) {
    int move_method = 0;
    switch (where) {
    case Where::BEGIN:
        move_method = SEEK_SET;
        break;
    case Where::CURRENT:
        move_method = SEEK_CUR;
        break;
    default:
        move_method = SEEK_END;
        break;
    }
    return ::lseek(fd, offset, move_method) != -1;
}

bool ReserveFileSpace(Handle fd, int64_t length) { return ::posix_fallocate(fd, 0, length) == 0; }

bool ReserveFileSpace(Handle fd, int64_t offset, int64_t length) {
    return ::posix_fallocate(fd, offset, length) == 0;
}

int64_t GetFileSize(Handle fd) {
    int64_t backup = GetPosition(fd);
    if (backup == -1 || !SetPosition(fd, 0, SEEK_END)) {
        return -1;
    }
    int64_t size = GetPosition(fd);
    SetPosition(fd, backup, SEEK_SET);
    return size;
}

int64_t GetFileSize(const std::string &p) {
    struct stat path_stat;
    if (::stat(p.c_str(), &path_stat) != 0) {
        return static_cast<int64_t>(-1);
    }
    if (!S_ISREG(path_stat.st_mode)) {
        return static_cast<int64_t>(-1);
    }
    return static_cast<int64_t>(path_stat.st_size);
}
bool ResizeFile(Handle fd, int64_t size) { return ::ftruncate(fd, size) == 0; }

#endif

// ------------------------
BinaryFile::BinaryFile()
    : fd_(INVALID_FILE_DESCRIPTOR) {}

BinaryFile::~BinaryFile() {
    if (IsValidFileHandle(fd_)) {
        ::sparrow::Close(fd_);
    }
}

bool BinaryFile::Init(const std::string &name, int option, bool share_read) {
    if (IsValidFileHandle(fd_)) {
        ::sparrow::Close(fd_);
    }
    fd_ = ::sparrow::NewFile(name, option, share_read);
    return IsValidFileHandle(fd_);
}

int32_t BinaryFile::Read(void *buf, int32_t len) { return ::sparrow::Read(fd_, buf, len); }

int32_t BinaryFile::Write(const void *buf, int32_t len) { return ::sparrow::Write(fd_, buf, len); }

int64_t BinaryFile::GetPosition() { return ::sparrow::GetPosition(fd_); }

bool BinaryFile::SetPosition(int64_t offset, Where where) {
    return ::sparrow::SetPosition(fd_, offset, where);
}

bool BinaryFile::Reserve(int64_t length) {
    if (IsValidFileHandle(fd_)) {
        return ::sparrow::ReserveFileSpace(fd_, length);
    }
    return false;
}

void BinaryFile::Reset() {
    if (IsValidFileHandle(fd_)) {
        ::sparrow::Close(fd_);
        fd_ = INVALID_FILE_DESCRIPTOR;
    }
}

} // namespace sparrow
