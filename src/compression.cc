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

#include "sparrow/compression.h"

#include <cstdlib>
#include <cstring>
#include <zlib.h>

namespace sparrow {

static std::string ZlibError(int code) {
    switch (code) {
        case Z_ERRNO: return "zlib: I/O error";
        case Z_STREAM_ERROR: return "zlib: stream error";
        case Z_DATA_ERROR: return "zlib: data error";
        case Z_MEM_ERROR: return "zlib: memory error";
        case Z_BUF_ERROR: return "zlib: buffer error";
        case Z_VERSION_ERROR: return "zlib: version error";
        default: return "zlib: unknown error";
    }
}

std::string GzipCompress(const void* data, size_t length, int level) {
    if (data == nullptr || length == 0) return std::string();

    z_stream stream;
    std::memset(&stream, 0, sizeof(stream));
    int ret = deflateInit2(&stream, level, Z_DEFLATED, 15 + 16, 8, Z_DEFAULT_STRATEGY);
    if (ret != Z_OK) return std::string();

    stream.next_in = static_cast<const Bytef*>(data);
    stream.avail_in = static_cast<uInt>(length);

    std::string output;
    output.resize(deflateBound(&stream, static_cast<uLong>(length)));

    stream.next_out = reinterpret_cast<Bytef*>(&output[0]);
    stream.avail_out = static_cast<uInt>(output.size());

    ret = deflate(&stream, Z_FINISH);
    deflateEnd(&stream);

    if (ret != Z_STREAM_END) return std::string();
    output.resize(stream.total_out);
    return output;
}

std::string GzipDecompress(const void* data, size_t length) {
    if (data == nullptr || length == 0) return std::string();

    z_stream stream;
    std::memset(&stream, 0, sizeof(stream));
    int ret = inflateInit2(&stream, 15 + 16);
    if (ret != Z_OK) return std::string();

    stream.next_in = static_cast<const Bytef*>(data);
    stream.avail_in = static_cast<uInt>(length);

    std::string output;
    output.resize(length * 4);  // reasonable estimate

    while (true) {
        stream.next_out =
            reinterpret_cast<Bytef*>(&output[0] + stream.total_out);
        stream.avail_out = static_cast<uInt>(output.size() - stream.total_out);

        ret = inflate(&stream, Z_NO_FLUSH);
        if (ret == Z_STREAM_END) break;
        if (ret != Z_OK && ret != Z_BUF_ERROR) {
            inflateEnd(&stream);
            return std::string();
        }
        if (stream.avail_out == 0) {
            output.resize(output.size() * 2);
        }
    }
    inflateEnd(&stream);
    output.resize(stream.total_out);
    return output;
}

std::string ZlibCompress(const void* data, size_t length, int level) {
    if (data == nullptr || length == 0) return std::string();

    z_stream stream;
    std::memset(&stream, 0, sizeof(stream));
    int ret = deflateInit(&stream, level);
    if (ret != Z_OK) return std::string();

    stream.next_in = static_cast<const Bytef*>(data);
    stream.avail_in = static_cast<uInt>(length);

    std::string output;
    output.resize(deflateBound(&stream, static_cast<uLong>(length)));

    stream.next_out = reinterpret_cast<Bytef*>(&output[0]);
    stream.avail_out = static_cast<uInt>(output.size());

    ret = deflate(&stream, Z_FINISH);
    deflateEnd(&stream);

    if (ret != Z_STREAM_END) return std::string();
    output.resize(stream.total_out);
    return output;
}

std::string ZlibDecompress(const void* data, size_t length) {
    if (data == nullptr || length == 0) return std::string();

    z_stream stream;
    std::memset(&stream, 0, sizeof(stream));
    int ret = inflateInit(&stream);
    if (ret != Z_OK) return std::string();

    stream.next_in = static_cast<const Bytef*>(data);
    stream.avail_in = static_cast<uInt>(length);

    std::string output;
    output.resize(length * 4);

    while (true) {
        stream.next_out =
            reinterpret_cast<Bytef*>(&output[0] + stream.total_out);
        stream.avail_out = static_cast<uInt>(output.size() - stream.total_out);

        ret = inflate(&stream, Z_NO_FLUSH);
        if (ret == Z_STREAM_END) break;
        if (ret != Z_OK && ret != Z_BUF_ERROR) {
            inflateEnd(&stream);
            return std::string();
        }
        if (stream.avail_out == 0) {
            output.resize(output.size() * 2);
        }
    }
    inflateEnd(&stream);
    output.resize(stream.total_out);
    return output;
}

}  // namespace sparrow
