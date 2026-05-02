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

#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 700
#endif

#include "sparrow/c/file.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

sp_handle_t spf_open(const char *path, int op, int share_read) {
    int flags = 0;
    int prms = 0;

    if (op & FS_READ_ONLY) {
        flags |= O_RDONLY;
    } else if (op & FS_WRITE_ONLY) {
        flags |= O_WRONLY;
    } else if (op & FS_READ_WRITE) {
        flags |= O_RDWR;
    }

    if (op & FS_CREATE) {
        flags |= O_CREAT;
    } else if (op & FS_TRUNCATE) {
        flags |= O_TRUNC;
    }

    if (share_read) {
        prms = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;
    } else {
        prms = S_IRUSR | S_IWUSR;
    }
    return open(path, flags, prms);
}

int spf_read_offset(sp_handle_t fd, void *buff, int size, int64_t offset) {
    return (int)pread(fd, buff, size, offset);
}
int spf_read(sp_handle_t fd, void *buff, int size) { return (int)read(fd, buff, size); }
int spf_write_offset(sp_handle_t fd, const void *buff, int size, int64_t offset) {
    return (int)pwrite(fd, buff, size, offset);
}
int spf_write(sp_handle_t fd, const void *buff, int size) { return (int)write(fd, buff, size); }
int spf_close(sp_handle_t fd) { return close(fd); }
int64_t spf_offset(sp_handle_t fd) { return (int64_t)lseek(fd, 0, SEEK_CUR); }

int spf_set_offset(sp_handle_t fd, int64_t offset, enum sp_where_t wh) {
    int move_method = 0;
    switch (wh) {
    case FSW_BEGIN:
        move_method = SEEK_SET;
        break;
    case FSW_CURRENT:
        move_method = SEEK_CUR;
        break;
    default:
        move_method = SEEK_END;
        break;
    }
    return lseek(fd, offset, move_method) == (off_t)-1 ? -1 : 0;
}

int spf_reserve(sp_handle_t fd, int64_t offset, int64_t length) {
    return posix_fallocate(fd, offset, length);
}

int64_t spf_size(sp_handle_t fd) {
    int64_t size, backup = spf_offset(fd);
    if (backup == -1 || !spf_set_offset(fd, 0, FSW_END)) {
        return -1;
    }
    size = spf_offset(fd);
    spf_set_offset(fd, backup, FSW_BEGIN);
    return size;
}

int spf_truncate(sp_handle_t fd, int64_t size) { return ftruncate(fd, size); }

int64_t sp_file_size(const char *p) {
    struct stat path_stat;
    if (stat(p, &path_stat) != 0) {
        return -1;
    }
    if (!S_ISREG(path_stat.st_mode)) {
        return -1;
    }
    return (int64_t)(path_stat.st_size);
}
int sp_file_delete(const char *p) { return unlink(p); }
int sp_file_exists(const char *p) {
    if (access(p, F_OK) == 0) {
        return 1;
    }
    return 0;
}
int sp_file_rename(const char *oldpath, const char *newpath) { return rename(oldpath, newpath); }
int sp_mk_dir(const char *dir) { return mkdir(dir, 0755); }
int sp_rm_dir(const char *dir) { return rmdir(dir); }
