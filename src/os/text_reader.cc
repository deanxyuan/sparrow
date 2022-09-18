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

#include "sparrow/text_reader.h"

namespace sparrow {

ALineOfData::ALineOfData(/* args */)
    : line_(0) {}

ALineOfData::~ALineOfData() {}

uint32_t ALineOfData::Line() const { return line_; }

const std::string &ALineOfData::Data() const { return data_; }

LineIterator::LineIterator(/* args */)
    : reader_(nullptr)
    , end_of_file_(true) {}

LineIterator::LineIterator(internal::NextLineInterface *reader, bool eof)
    : reader_(reader)
    , end_of_file_(eof) {}

LineIterator::LineIterator(internal::NextLineInterface *reader, const ALineOfData &data, bool eof)
    : reader_(reader)
    , end_of_file_(eof)
    , one_line_data_(data) {}

LineIterator::~LineIterator() {}

bool LineIterator::operator==(const LineIterator &oth) {
    if (reader_ == oth.reader_ && end_of_file_ == oth.end_of_file_ &&
        one_line_data_.line_ == oth.one_line_data_.line_) {
        return true;
    }
    return false;
}

LineIterator &LineIterator::operator++() {
    if (reader_) {
        end_of_file_ = !reader_->NextLine(&one_line_data_.data_, &one_line_data_.line_);
    }
    return *this;
}

const LineIterator LineIterator::operator++(int) {
    LineIterator ret = *this;
    if (reader_) {
        end_of_file_ = !reader_->NextLine(&one_line_data_.data_, &one_line_data_.line_);
    }
    return ret;
}

ALineOfData &LineIterator::operator*() { return one_line_data_; }

ALineOfData *LineIterator::operator->() { return &one_line_data_; }

// ---------------------------------------------

bool TextFileReader::open(const std::string &path) {
    stream_.open(path);
    return stream_.is_open();
}

LineIterator TextFileReader::begin() {
    ALineOfData data;
    bool eof = !NextLine(&data.data_, &data.line_);
    return LineIterator(this, data, eof);
}

LineIterator TextFileReader::end() { return LineIterator(this, true); }

bool TextFileReader::NextLine(std::string *data, uint32_t *line) {
    if (!stream_.is_open() || stream_.eof()) {
        data->clear();
        *line = 0;
        return false;
    }

    (*line)++;

    std::string temp;
    std::getline(stream_, temp);
    data->swap(temp);
    return true;
}

TextDataReader::TextDataReader(const char *data, size_t len) { stream_ << std::string(data, len); }

LineIterator TextDataReader::begin() {
    ALineOfData data;
    bool eof = !NextLine(&data.data_, &data.line_);
    return LineIterator(this, data, eof);
}

LineIterator TextDataReader::end() { return LineIterator(this, true); }

bool TextDataReader::NextLine(std::string *data, uint32_t *line) {
    if (stream_.eof()) {
        data->clear();
        *line = 0;
        return false;
    }

    (*line)++;

    std::string temp;
    std::getline(stream_, temp);
    data->swap(temp);

    return true;
}
} // namespace sparrow
