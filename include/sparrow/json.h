//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//
#ifndef SPARROW_JSON_H_
#define SPARROW_JSON_H_

#include "sparrow/c/json.h"

#include <string>
#include <utility>

namespace sp {

class Json {
public:
    // ---- Construction / Destruction ----

    Json() : root_(sp_json_null_new()) {}

    Json(const Json& other) : root_(sp_json_dup(other.root_, 1)) {}

    Json(Json&& other) noexcept : root_(other.root_) {
        other.root_ = sp_json_null_new();
    }

    ~Json() { sp_json_delete(root_); }

    Json& operator=(const Json& other) {
        if (this != &other) {
            sp_json_delete(root_);
            root_ = sp_json_dup(other.root_, 1);
        }
        return *this;
    }

    Json& operator=(Json&& other) noexcept {
        if (this != &other) {
            sp_json_delete(root_);
            root_ = other.root_;
            other.root_ = sp_json_null_new();
        }
        return *this;
    }

    // ---- Parsing ----

    static Json Parse(const char* str) {
        Json j;
        sp_json_delete(j.root_);
        j.root_ = sp_json_parse(str);
        if (!j.root_) j.root_ = sp_json_null_new();
        return j;
    }

    static Json Parse(const std::string& str) { return Parse(str.c_str()); }

    // ---- Serialization ----

    std::string Dump() const {
        char* s = sp_json_print_unformatted(root_);
        std::string result(s ? s : "null");
        if (s) sp_json_free(s);
        return result;
    }

    std::string DumpPretty() const {
        char* s = sp_json_print(root_);
        std::string result(s ? s : "null");
        if (s) sp_json_free(s);
        return result;
    }

    // ---- Type queries ----

    bool IsNull() const   { return sp_json_is_null(root_); }
    bool IsBool() const   { return sp_json_is_bool(root_); }
    bool IsInt() const    { return sp_json_is_int(root_); }
    bool IsNumber() const { return sp_json_is_number(root_); }
    bool IsString() const { return sp_json_is_string(root_); }
    bool IsArray() const  { return sp_json_is_array(root_); }
    bool IsObject() const { return sp_json_is_object(root_); }

    // ---- Value accessors ----

    bool AsBool(bool def = false) const {
        if (IsBool()) return root_->valueint != 0;
        if (IsInt()) return sp_json_int_value(root_) != 0;
        return def;
    }

    long long AsInt(long long def = 0) const {
        if (IsInt()) return sp_json_int_value(root_);
        if (IsNumber()) return static_cast<long long>(sp_json_number_value(root_));
        return def;
    }

    double AsNumber(double def = 0.0) const {
        if (IsNumber()) return sp_json_number_value(root_);
        if (IsInt()) return static_cast<double>(sp_json_int_value(root_));
        return def;
    }

    std::string AsString(const std::string& def = "") const {
        if (!IsString()) return def;
        const char* s = sp_json_string_value(root_);
        return s ? std::string(s) : def;
    }

    // ---- Array operations ----

    size_t Size() const {
        return IsArray() || IsObject() ? static_cast<size_t>(sp_json_array_size(root_)) : 0;
    }

    Json operator[](size_t index) const {
        sp_json_t* child = sp_json_array_get(root_, static_cast<int>(index));
        if (!child) return Json();  // null
        Json j;
        sp_json_delete(j.root_);
        j.root_ = sp_json_dup(child, 1);
        return j;
    }

    void Push(Json value) {
        if (!IsArray()) return;
        sp_json_t* item = value.root_;
        value.root_ = sp_json_null_new();  // transfer ownership
        sp_json_array_add(root_, item);
    }

    // ---- Object operations ----

    bool Has(const std::string& key) const {
        return sp_json_object_has(root_, key.c_str()) != 0;
    }

    Json operator[](const std::string& key) const {
        sp_json_t* child = sp_json_object_get(root_, key.c_str());
        if (!child) return Json();  // null
        Json j;
        sp_json_delete(j.root_);
        j.root_ = sp_json_dup(child, 1);
        return j;
    }

    void Set(const std::string& key, Json value) {
        if (!IsObject()) return;
        // Remove existing key first (cJSON appends, not replaces)
        sp_json_object_delete_item(root_, key.c_str());
        sp_json_t* item = value.root_;
        value.root_ = sp_json_null_new();  // transfer ownership
        sp_json_object_add(root_, key.c_str(), item);
    }

    // ---- Static factories ----

    static Json Null() {
        Json j;
        sp_json_delete(j.root_);
        j.root_ = sp_json_null_new();
        return j;
    }

    static Json Bool(bool v) {
        Json j;
        sp_json_delete(j.root_);
        j.root_ = sp_json_bool_new(v ? 1 : 0);
        return j;
    }

    static Json Int(long long v) {
        Json j;
        sp_json_delete(j.root_);
        j.root_ = sp_json_int_new(v);
        return j;
    }

    static Json Number(double v) {
        Json j;
        sp_json_delete(j.root_);
        j.root_ = sp_json_number_new(v);
        return j;
    }

    static Json String(const std::string& v) {
        Json j;
        sp_json_delete(j.root_);
        j.root_ = sp_json_string_new(v.c_str());
        return j;
    }

    static Json Array() {
        Json j;
        sp_json_delete(j.root_);
        j.root_ = sp_json_array_new();
        return j;
    }

    static Json Object() {
        Json j;
        sp_json_delete(j.root_);
        j.root_ = sp_json_object_new();
        return j;
    }

    // ---- Iterators ----

    class iterator {
    public:
        explicit iterator(sp_json_t* p) : ptr_(p) {}

        Json operator*() const {
            Json j;
            sp_json_delete(j.root_);
            j.root_ = sp_json_dup(ptr_, 1);
            return j;
        }
        iterator& operator++() { ptr_ = ptr_->next; return *this; }
        iterator operator++(int) { iterator t = *this; ptr_ = ptr_->next; return t; }
        bool operator==(const iterator& o) const { return ptr_ == o.ptr_; }
        bool operator!=(const iterator& o) const { return ptr_ != o.ptr_; }

        // Object iteration: key accessor
        const char* key() const { return ptr_->string; }

    private:
        sp_json_t* ptr_;
    };

    iterator begin() const {
        return iterator((IsArray() || IsObject()) ? root_->child : nullptr);
    }
    iterator end() const { return iterator(nullptr); }

private:
    explicit Json(sp_json_t* root) : root_(root) {}

    sp_json_t* root_;
};

}  // namespace sp

#endif  // SPARROW_JSON_H_
