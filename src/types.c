//
// Copyright 2023 The Sparrow Authors.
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
