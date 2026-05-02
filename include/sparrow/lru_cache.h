//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#ifndef SPARROW_LRU_CACHE_H_
#define SPARROW_LRU_CACHE_H_

#include <cstddef>
#include <list>
#include <unordered_map>
#include <utility>

namespace sparrow {

template <typename Key, typename Value>
class LRUCache {
public:
    explicit LRUCache(size_t capacity) : capacity_(capacity) {}

    void Put(const Key& key, const Value& value) {
        auto it = map_.find(key);
        if (it != map_.end()) {
            list_.erase(it->second);
        }
        list_.push_front({key, value});
        map_[key] = list_.begin();
        if (map_.size() > capacity_) {
            auto last = list_.end();
            --last;
            map_.erase(last->first);
            list_.pop_back();
        }
    }

    const Value* Get(const Key& key) {
        auto it = map_.find(key);
        if (it == map_.end()) return nullptr;
        list_.splice(list_.begin(), list_, it->second);
        return &it->second->second;
    }

    bool Contains(const Key& key) const { return map_.find(key) != map_.end(); }

    void Erase(const Key& key) {
        auto it = map_.find(key);
        if (it != map_.end()) {
            list_.erase(it->second);
            map_.erase(it);
        }
    }

    void Clear() {
        list_.clear();
        map_.clear();
    }

    size_t Size() const { return map_.size(); }

private:
    size_t capacity_;
    std::list<std::pair<Key, Value>> list_;
    std::unordered_map<Key, typename decltype(list_)::iterator> map_;
};

}  // namespace sparrow

#endif  // SPARROW_LRU_CACHE_H_
