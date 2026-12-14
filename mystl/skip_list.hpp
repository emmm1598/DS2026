#ifndef MYSTL_SKIP_LIST_HPP
#define MYSTL_SKIP_LIST_HPP

#include <cstddef>

#include "vector.hpp"

namespace mystl {

template <class Key>
class skip_list {
private:
    struct node {
        Key key;
        vector<node*> next;
        node(const Key& k, int level) : key(k), next(level, nullptr) {}
    };

    node* head_;
    size_type size_;
    int max_level_;
    unsigned long long random_state_;

    unsigned long long next_random() {
        unsigned long long x = random_state_;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        random_state_ = x;
        return x;
    }

    int random_level() {
        int level = 1;
        while (level < max_level_ && (next_random() & 1ULL)) ++level;
        return level;
    }

    static bool equal_key(const Key& a, const Key& b) {
        return !(a < b) && !(b < a);
    }

    void destroy() {
        node* current = head_->next[0];
        while (current) {
            node* next = current->next[0];
            delete current;
            current = next;
        }
        for (int i = 0; i < max_level_; ++i) head_->next[i] = nullptr;
        size_ = 0;
    }

public:
    explicit skip_list(int max_level = 16)
        : head_(new node(Key(), max_level)),
          size_(0),
          max_level_(max_level < 1 ? 1 : max_level),
          random_state_(0x9e3779b97f4a7c15ULL) {
        if (head_->next.size() < static_cast<size_type>(max_level_)) {
            head_->next.resize(max_level_);
        }
    }

    skip_list(const skip_list&) = delete;
    skip_list& operator=(const skip_list&) = delete;

    ~skip_list() {
        destroy();
        delete head_;
    }

    bool empty() const noexcept { return size_ == 0; }
    size_type size() const noexcept { return size_; }

    bool contains(const Key& key) const {
        node* current = head_;
        for (int level = max_level_ - 1; level >= 0; --level) {
            while (current->next[level] && current->next[level]->key < key) {
                current = current->next[level];
            }
        }
        node* candidate = current->next[0];
        return candidate && equal_key(candidate->key, key);
    }

    bool insert(const Key& key) {
        vector<node*> update(max_level_, nullptr);
        node* current = head_;
        for (int level = max_level_ - 1; level >= 0; --level) {
            while (current->next[level] && current->next[level]->key < key) {
                current = current->next[level];
            }
            update[level] = current;
        }
        node* candidate = current->next[0];
        if (candidate && equal_key(candidate->key, key)) return false;
        int level = random_level();
        node* item = new node(key, max_level_);
        for (int i = 0; i < level; ++i) {
            item->next[i] = update[i]->next[i];
            update[i]->next[i] = item;
        }
        ++size_;
        return true;
    }

    bool erase(const Key& key) {
        vector<node*> update(max_level_, nullptr);
        node* current = head_;
        for (int level = max_level_ - 1; level >= 0; --level) {
            while (current->next[level] && current->next[level]->key < key) {
                current = current->next[level];
            }
            update[level] = current;
        }
        node* target = current->next[0];
        if (!target || !equal_key(target->key, key)) return false;
        for (int level = 0; level < max_level_; ++level) {
            if (update[level]->next[level] == target) {
                update[level]->next[level] = target->next[level];
            }
        }
        delete target;
        --size_;
        return true;
    }
};

}  // namespace mystl

#endif
