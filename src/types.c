//
// Copyright 2023 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#include "sparrow/c/types.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct sp_buffer_t *sp_buffer_alloc(int len) {
    struct sp_buffer_t *p = malloc(sizeof(struct sp_buffer_t) + len);
    if (p != NULL) p->length = len;
    return p;
}

struct sp_buffer_t *sp_buffer_from(const void *data, int len) {
    struct sp_buffer_t *p = malloc(sizeof(struct sp_buffer_t) + len);
    if (p != NULL) {
        memcpy(p->data, data, len);
        p->length = len;
    }
    return p;
}

void sp_buffer_free(struct sp_buffer_t *ptr) {
    if (ptr) free(ptr);
}
