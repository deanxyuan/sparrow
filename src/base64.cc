//
// Copyright 2025 The Sparrow Authors.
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

#include "sparrow/c/base64.h"
#include "sparrow/c/types.h"

#include <cstring>

static const char kEncodeTable[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static const char kUrlEncodeTable[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

static unsigned char DecodeChar(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+' || c == '-') return 62;
    if (c == '/' || c == '_') return 63;
    if (c == '=') return 0;  // padding
    return 0xFF;
}

static void Encode(const void* input, int len, struct sp_buffer_t** output, const char* table,
                   bool padding) {
    const unsigned char* data = static_cast<const unsigned char*>(input);
    int out_len = ((len + 2) / 3) * 4;
    *output = sp_buffer_alloc(out_len + 1);

    char* out = (*output)->data;
    int j = 0;
    for (int i = 0; i < len; i += 3) {
        unsigned int triple = static_cast<unsigned int>(data[i]) << 16;
        if (i + 1 < len) triple |= static_cast<unsigned int>(data[i + 1]) << 8;
        if (i + 2 < len) triple |= data[i + 2];

        out[j++] = table[(triple >> 18) & 0x3F];
        out[j++] = table[(triple >> 12) & 0x3F];
        out[j++] = (i + 1 < len) ? table[(triple >> 6) & 0x3F] : (padding ? '=' : '\0');
        out[j++] = (i + 2 < len) ? table[triple & 0x3F] : (padding ? '=' : '\0');
    }
    if (!padding) {
        while (j > 0 && out[j - 1] == '\0') --j;
    }
    (*output)->length = j;
}

static int Decode(const void* input, int len, struct sp_buffer_t** output) {
    const char* data = static_cast<const char*>(input);

    // Pad to multiple of 4 (base64url may omit padding)
    int pad = (4 - (len % 4)) % 4;
    int padded_len = len;
    char pad_buf[4] = {};
    if (pad > 0) {
        for (int p = 0; p < pad; ++p) pad_buf[p] = '=';
    }

    int eq_count = pad;
    if (len >= 1 && data[len - 1] == '=') ++eq_count;
    if (len >= 2 && data[len - 2] == '=') ++eq_count;

    int out_len = ((padded_len + pad) / 4) * 3 - eq_count;
    if (out_len <= 0) return -1;
    *output = sp_buffer_alloc(out_len);

    unsigned char* out = reinterpret_cast<unsigned char*>((*output)->data);
    int j = 0;
    for (int i = 0; i < padded_len; i += 4) {
        unsigned int quad = 0;
        for (int k = 0; k < 4; ++k) {
            int idx = i + k;
            char c = (idx < len) ? data[idx] : pad_buf[idx - len];
            if (c == '=') { quad <<= 6; continue; }
            unsigned char v = DecodeChar(c);
            if (v == 0xFF) return -1;
            quad = (quad << 6) | v;
        }
        if (j < out_len) out[j++] = (quad >> 16) & 0xFF;
        if (j < out_len) out[j++] = (quad >> 8) & 0xFF;
        if (j < out_len) out[j++] = quad & 0xFF;
    }
    (*output)->length = out_len;
    return 0;
}

extern "C" {

void Base64Encode(const void* input, int len, struct sp_buffer_t** output) {
    Encode(input, len, output, kEncodeTable, true);
}

int Base64Decode(const void* input, int len, struct sp_buffer_t** output) {
    return Decode(input, len, output);
}

void Base64UrlEncode(const void* input, int len, Base64UrlEncodePolicy policy,
                      struct sp_buffer_t** output) {
    Encode(input, len, output, kUrlEncodeTable, policy == INCLUDE_PADDING);
}

int Base64UrlDecode(const void* input, int len, Base64UrlDecodePolicy policy,
                     struct sp_buffer_t** output) {
    if (policy == DISALLOW_PADDING) {
        for (int i = 0; i < len; ++i) {
            if (static_cast<const char*>(input)[i] == '=') return -1;
        }
    }
    return Decode(input, len, output);
}

}  // extern "C"
