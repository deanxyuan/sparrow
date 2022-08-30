// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef SPARROW_BASE64_BASE64_H_
#define SPARROW_BASE64_BASE64_H_

#include <string>

namespace sparrow {

// Encodes the input string in base64.
void Base64Encode(const std::string &input, std::string *output);

// Decodes the base64 input string.  Returns true if successful and false
// otherwise. The output string is only modified if successful. The decoding can
// be done in-place.
bool Base64Decode(const std::string &input, std::string *output);

} // namespace sparrow

#endif // SPARROW_BASE64_BASE64_H_
