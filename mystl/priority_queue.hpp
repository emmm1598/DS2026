#ifndef MYSTL_PRIORITY_QUEUE_HPP
#define MYSTL_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <stdexcept>

#include "common.hpp"
#include "vector.hpp"

namespace mystl {

template <class T>
struct greater {
    bool operator()(const T& a, const T& b) const { return a > b; }
};

template <class T, class Compare = less<T>>
class binary_heap {
private:
    vector<T> data_;
    Compare compare_;

    bool higher(const T& a, const T& b) const { return compare_(b, a); }

    void sift_up(size_type index) {
        while (index > 0) {
            size_type parent = (index - 1) / 2;
            if (!higher(data_[index], data_[parent])) break;
            mystl::swap(data_[index], data_[parent]);
            index = parent;
        }
    }

    void sift_down(size_type index) {
        size_type n = data_.size();
        while (true) {
            size_type left = index * 2 + 1;
            if (left >= n) break;
            size_type best = left;
            size_type right = left + 1;
            if (right < n && higher(data_[right], data_[left])) best = right;
            if (!higher(data_[best], data_[index])) break;
            mystl::swap(data_[index], data_[best]);
            index = best;
        }
    }

public:
    binary_heap() = default;
    explicit binary_heap(const Compare& compare) : compare_(compare) {}

    bool empty() const noexcept { return data_.empty(); }
    size_type size() const noexcept { return data_.size(); }
    void clear() noexcept { data_.clear(); }

    void push(const T& value) {
        data_.push_back(value);
        sift_up(data_.size() - 1);
    }

    void pop() {
        if (data_.empty()) throw std::out_of_range("mystl::binary_heap::pop on empty heap");
        mystl::swap(data_[0], data_[data_.size() - 1]);
        data_.pop_back();
        if (!data_.empty()) sift_down(0);
    }

    T& top() {
        if (data_.empty()) throw std::out_of_range("mystl::binary_heap::top on empty heap");
        return data_[0];
    }

    const T& top() const {
        if (data_.empty()) throw std::out_of_range("mystl::binary_heap::top on empty heap");
        return data_[0];
    }
};

template <class T, class Compare = less<T>>
class leftist_heap {
private:
    struct node {
        T value;
        node* left;
        node* right;
        size_type dist;
        explicit node(const T& v) : value(v), left(nullptr), right(nullptr), dist(1) {}
    };

    node* root_;
    size_type size_;
    Compare compare_;

    bool higher(const T& a, const T& b) const { return compare_(b, a); }

    static size_type distance(node* current) { return current ? current->dist : 0; }

    node* merge(node* a, node* b) {
        if (!a) return b;
        if (!b) return a;
        if (higher(b->value, a->value)) mystl::swap(a, b);
        a->right = merge(a->right, b);
        if (distance(a->left) < distance(a->right)) mystl::swap(a->left, a->right);
        a->dist = distance(a->right) + 1;
        return a;
    }

    static void destroy(node* current) {
        if (!current) return;
        destroy(current->left);
        destroy(current->right);
        delete current;
    }

public:
    leftist_heap() : root_(nullptr), size_(0) {}
    explicit leftist_heap(const Compare& compare) : root_(nullptr), size_(0), compare_(compare) {}
    leftist_heap(const leftist_heap&) = delete;
    leftist_heap& operator=(const leftist_heap&) = delete;

    ~leftist_heap() { clear(); }

    bool empty() const noexcept { return root_ == nullptr; }
    size_type size() const noexcept { return size_; }
    void clear() noexcept {
        destroy(root_);
        root_ = nullptr;
        size_ = 0;
    }

    void push(const T& value) {
        root_ = merge(root_, new node(value));
        ++size_;
    }

    void pop() {
        if (!root_) throw std::out_of_range("mystl::leftist_heap::pop on empty heap");
        node* old = root_;
        root_ = merge(root_->left, root_->right);
        delete old;
        --size_;
    }

    T& top() {
        if (!root_) throw std::out_of_range("mystl::leftist_heap::top on empty heap");
        return root_->value;
    }

    const T& top() const {
        if (!root_) throw std::out_of_range("mystl::leftist_heap::top on empty heap");
        return root_->value;
    }
};

}  // namespace mystl

#endif
