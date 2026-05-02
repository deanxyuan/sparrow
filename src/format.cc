//
// Copyright 2022 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#include "sparrow/c/format.h"

#include <ctype.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int __hex_char_to_int(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

static void __hex_encode_byte(unsigned char input, char output[2], const char *alphabet) {

    char *res = output;
    char *ptr = res + 2;

    for (int i = 0; i < 2; i++) {
        *(--ptr) = alphabet[input & 0x0f];
        input >>= 4;
    }
}

static int __hex_decode_byte(const char input[2], char* out) {
    int hi = __hex_char_to_int(input[0]);
    if (hi < 0) return -1;
    int lo = __hex_char_to_int(input[1]);
    if (lo < 0) return -1;
    *out = static_cast<char>((hi << 4) | lo);
    return 0;
}

static int __hex_encode_upper(const char *input, int input_size, char *output) {
    int i = 0;

    while (i < input_size) {
        __hex_encode_byte(static_cast<unsigned char>(input[i]), &output[i * 2], "0123456789ABCDEF");
        i++;
    }

    return i * 2;
}

static int __hex_encode_lower(const char *input, int input_size, char *output) {
    int i = 0;

    while (i < input_size) {
        __hex_encode_byte(static_cast<unsigned char>(input[i]), &output[i * 2], "0123456789abcdef");
        i++;
    }

    return i * 2;
}

extern "C" {

struct sp_buffer_t *sp_printf(const char *format, ...) {
    va_list args;
    int ret;
    size_t strp_buflen;

#ifdef _WIN32

    /* Determine the length. */
    va_start(args, format);
    ret = _vscprintf(format, args);
    va_end(args);
    if (ret < 0) {
        return NULL;
    }

    /* Allocate a new buffer, with space for the NUL terminator. */
    strp_buflen = static_cast<size_t>(ret) + 1;
    struct sp_buffer_t *text = sp_buffer_alloc(static_cast<int>(strp_buflen));

    /* Print to the buffer. */
    va_start(args, format);
    vsnprintf_s(&text->data[0], strp_buflen, _TRUNCATE, format, args);

#else

    char buf[128];

    /* Use a constant-sized buffer to determine the length. */
    va_start(args, format);
    ret = vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);
    if (ret < 0) {
        return NULL;
    }

    /* Return early if we have all the bytes. */
    if (static_cast<size_t>(ret) <= sizeof(buf)) {
        return sp_buffer_from(buf, ret);
    }

    /* Allocate a new buffer, with space for the NUL terminator. */
    strp_buflen = static_cast<size_t>(ret) + 1;
    struct sp_buffer_t *text = sp_buffer_alloc(strp_buflen);

    /* Try again using the larger buffer. */
    va_start(args, format);
    vsnprintf(&text->data[0], strp_buflen, format, args);

#endif

    va_end(args);
    text->length--;
    return text;
}

int sp_string_trim(const char *input, int input_size, char *output) {
    if (input == NULL || input_size <= 0 || output == NULL) {
        return 0;
    }

    const char *first = input;
    const char *end = first + input_size;
    const char *last = end - 1;

    while (first < end) {
        if (isspace(*first)) {
            first++;
        } else {
            break;
        }
    }

    if (first == end) return 0;

    while (last > first) {
        if (isspace(*last)) {
            last--;
        } else {
            break;
        }
    }

    int copy_bytes = static_cast<int>(last - first + 1);
    memcpy(output, first, static_cast<size_t>(copy_bytes));
    return copy_bytes;
}

static int is_delimiter(char c, const char *delimiters) {
    for (const char *d = delimiters; *d != '\0'; ++d) {
        if (c == *d) return 1;
    }
    return 0;
}

int sp_string_split(const char *target, const char *delimiters,
                    void (*callback)(const char *str, void *usr), void *usr) {

    if (target == NULL || delimiters == NULL) {
        return -1;
    }

    int count = 0;
    const char *p = target;
    const char *start = NULL;

    for (;;) {
        if (*p == '\0' || is_delimiter(*p, delimiters)) {
            if (start != NULL) {
                // Copy token to stack buffer for null-termination.
                size_t toklen = (size_t)(p - start);
                char tokbuf[256];
                char *buf = tokbuf;
                if (toklen >= sizeof(tokbuf)) {
                    buf = (char *)malloc(toklen + 1);
                    if (!buf) break;
                }
                memcpy(buf, start, toklen);
                buf[toklen] = '\0';
                count++;
                callback(buf, usr);
                if (buf != tokbuf) free(buf);
                start = NULL;
            }
            if (*p == '\0') break;
        } else if (start == NULL) {
            start = p;
        }
        ++p;
    }

    return count;
}
#undef STRTOKEN

int sp_hex_encode(const char *input, int input_size, char *output, int upper_case) {
    return upper_case ? __hex_encode_upper(input, input_size, output)
                      : __hex_encode_lower(input, input_size, output);
}

int sp_hex_decode(const char *input, int input_size, char *output) {
    int i = 0, count = input_size / 2;

    while (i < count) {
        if (__hex_decode_byte(&input[i * 2], &output[i]) != 0) return -1;
        i++;
    }

    return i;
}
} // extern "C"
