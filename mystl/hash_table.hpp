#ifndef MYSTL_HASH_TABLE_HPP
#define MYSTL_HASH_TABLE_HPP

#include <cstddef>

#include "list.hpp"
#include "vector.hpp"

namespace mystl {

template <class Key>
class hash_table {
private:
    vector<list<Key>> buckets_;
    size_type count_;

    static size_type hash_key(const Key& key) {
        unsigned long long x = static_cast<unsigned long long>(key);
        x ^= x >> 33;
        x *= 0xff51afd7ed558ccdULL;
        x ^= x >> 33;
        x *= 0xc4ceb9fe1a85ec53ULL;
        x ^= x >> 33;
        return static_cast<size_type>(x);
    }

    void rehash(size_type new_bucket_count) {
        vector<list<Key>> next(new_bucket_count);
        for (size_type i = 0; i < buckets_.size(); ++i) {
            for (auto it = buckets_[i].begin(); it != buckets_[i].end(); ++it) {
                next[hash_key(*it) % new_bucket_count].push_back(*it);
            }
        }
        buckets_ = next;
    }

public:
    explicit hash_table(size_type bucket_count = 8)
        : buckets_(bucket_count < 8 ? 8 : bucket_count), count_(0) {}

    size_type size() const noexcept { return count_; }
    size_type bucket_count() const noexcept { return buckets_.size(); }
    bool empty() const noexcept { return count_ == 0; }

    void clear() {
        for (size_type i = 0; i < buckets_.size(); ++i) buckets_[i].clear();
        count_ = 0;
    }

    bool contains(const Key& key) const {
        size_type bucket = hash_key(key) % buckets_.size();
        for (auto it = buckets_[bucket].begin(); it != buckets_[bucket].end(); ++it) {
            if (*it == key) return true;
        }
        return false;
    }

    bool insert(const Key& key) {
        if (contains(key)) return false;
        if ((count_ + 1) * 10 > buckets_.size() * 7) rehash(buckets_.size() * 2);
        buckets_[hash_key(key) % buckets_.size()].push_back(key);
        ++count_;
        return true;
    }

    bool erase(const Key& key) {
        size_type bucket = hash_key(key) % buckets_.size();
        for (auto it = buckets_[bucket].begin(); it != buckets_[bucket].end(); ++it) {
            if (*it == key) {
                buckets_[bucket].erase(it);
                --count_;
                return true;
            }
        }
        return false;
    }
};

}  // namespace mystl

#endif
