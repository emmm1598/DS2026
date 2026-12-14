#ifndef MYSTL_QUEUE_HPP
#define MYSTL_QUEUE_HPP

#include <cstddef>
#include <stdexcept>

#include "vector.hpp"

namespace mystl {

template <class T>
class queue {
private:
    vector<T> data_;
    size_type head_;
    size_type count_;

    void grow() {
        size_type new_capacity = data_.size() ? data_.size() * 2 : 8;
        vector<T> next(new_capacity);
        for (size_type i = 0; i < count_; ++i) next[i] = (*this)[i];
        data_ = next;
        head_ = 0;
    }

    size_type physical(size_type logical) const {
        size_type capacity = data_.size();
        return capacity ? (head_ + logical) % capacity : 0;
    }

public:
    queue() : data_(8), head_(0), count_(0) {}

    bool empty() const noexcept { return count_ == 0; }
    size_type size() const noexcept { return count_; }
    void clear() noexcept { head_ = 0; count_ = 0; }

    void push(const T& value) {
        if (count_ == data_.size()) grow();
        data_[physical(count_)] = value;
        ++count_;
    }

    void pop() {
        if (count_ == 0) throw std::out_of_range("mystl::queue::pop on empty queue");
        head_ = (head_ + 1) % data_.size();
        --count_;
    }

    T& front() {
        if (count_ == 0) throw std::out_of_range("mystl::queue::front on empty queue");
        return data_[head_];
    }

    const T& front() const {
        if (count_ == 0) throw std::out_of_range("mystl::queue::front on empty queue");
        return data_[head_];
    }

    T& back() {
        if (count_ == 0) throw std::out_of_range("mystl::queue::back on empty queue");
        return data_[physical(count_ - 1)];
    }

    const T& back() const {
        if (count_ == 0) throw std::out_of_range("mystl::queue::back on empty queue");
        return data_[physical(count_ - 1)];
    }

    T& operator[](size_type logical_index) {
        if (logical_index >= count_) throw std::out_of_range("mystl::queue::operator[]");
        return data_[physical(logical_index)];
    }

    const T& operator[](size_type logical_index) const {
        if (logical_index >= count_) throw std::out_of_range("mystl::queue::operator[]");
        return data_[physical(logical_index)];
    }
};

}  // namespace mystl

#endif
