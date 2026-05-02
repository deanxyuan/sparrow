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

#include "test/util/testutil.h"

#include "sparrow/c/hash/md5.h"
#include "sparrow/c/hash/sha1.h"

#include <string>

static std::string HashResultToReadableString(const unsigned char *input, int32_t len) {
    std::string result;
    result.reserve(2 * len);

    for (int32_t i = 0; i < len; i++) {
        char temp[8] = {0};
        int bytes = snprintf(temp, sizeof(temp), "%02X", input[i]);
        result.append(temp, bytes);
    }
    return result;
}

TEST(hash, sha1) {
    // SHA1:DB8AC1C259EB89D4A131B253BACFCA5F319D54F2
    char buff[] = "HelloWorld";
    unsigned char result[SHA1_DIGEST_SIZE] = {0};
    struct sha1_ctx ctx;
    sha1_init_ctx(&ctx);
    sha1_process_bytes(&ctx, buff, strlen(buff));
    sha1_finish_ctx(&ctx, result);

    std::string str = HashResultToReadableString(result, SHA1_DIGEST_SIZE);
    ASSERT_EQ(str, "DB8AC1C259EB89D4A131B253BACFCA5F319D54F2");
}

TEST(hash, md5) {
    // MD5:68E109F0F40CA72A15E05CC22786F8E6
    char buff[] = "HelloWorld";
    unsigned char result[MD5_DIGEST_SIZE] = {0};
    struct md5_ctx ctx;
    md5_init_ctx(&ctx);
    md5_process_bytes(&ctx, buff, strlen(buff));
    md5_finish_ctx(&ctx, result);

    std::string str = HashResultToReadableString(result, MD5_DIGEST_SIZE);
    ASSERT_EQ(str, "68E109F0F40CA72A15E05CC22786F8E6");
}

RUN_ALL_TESTS()
