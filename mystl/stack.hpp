#ifndef MYSTL_STACK_HPP
#define MYSTL_STACK_HPP

#include "vector.hpp"

namespace mystl {

template <class T>
class stack {
private:
    vector<T> data_;

public:
    stack() = default;

    bool empty() const noexcept { return data_.empty(); }
    size_type size() const noexcept { return data_.size(); }
    void clear() noexcept { data_.clear(); }

    void push(const T& value) { data_.push_back(value); }

    void pop() { data_.pop_back(); }

    T& top() { return data_.back(); }
    const T& top() const { return data_.back(); }

    T& operator[](size_type index) { return data_[index]; }
    const T& operator[](size_type index) const { return data_[index]; }
};

}  // namespace mystl

#endif
