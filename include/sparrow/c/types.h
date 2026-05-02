//
// Copyright 2023 The Sparrow Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// ...

#ifndef SPARROW_C_TYPES_H_
#define SPARROW_C_TYPES_H_

#ifdef __cplusplus
extern "C" {
#endif

struct sp_buffer_t {
    int length;
    char data[];
};

struct sp_buffer_t *sp_buffer_alloc(int len);
struct sp_buffer_t *sp_buffer_from(const void *data, int len);
void sp_buffer_free(struct sp_buffer_t *ptr);

#ifdef __cplusplus
} /* end extern "C" */
#endif

#endif // SPARROW_C_TYPES_H_
