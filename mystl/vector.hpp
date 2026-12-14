#ifndef MYSTL_VECTOR_HPP
#define MYSTL_VECTOR_HPP

#include <cstddef>
#include <initializer_list>
#include <stdexcept>

#include "common.hpp"

namespace mystl {

template <class T>
class vector {
public:
    using value_type = T;
    using size_type = mystl::size_type;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;
    using iterator = T*;
    using const_iterator = const T*;

private:
    T* data_;
    size_type size_;
    size_type capacity_;

    void grow(size_type new_capacity) {
        if (new_capacity <= capacity_) return;
        T* next = new T[new_capacity];
        for (size_type i = 0; i < size_; ++i) next[i] = data_[i];
        delete[] data_;
        data_ = next;
        capacity_ = new_capacity;
    }

public:
    vector() noexcept : data_(nullptr), size_(0), capacity_(0) {}

    explicit vector(size_type n) : data_(nullptr), size_(n), capacity_(n) {
        data_ = n ? new T[n] : nullptr;
    }

    vector(size_type n, const T& value) : data_(nullptr), size_(n), capacity_(n) {
        data_ = n ? new T[n] : nullptr;
        for (size_type i = 0; i < n; ++i) data_[i] = value;
    }

    vector(std::initializer_list<T> values) : data_(nullptr), size_(0), capacity_(0) {
        reserve(values.size());
        for (const T& value : values) push_back(value);
    }

    vector(const vector& other) : data_(nullptr), size_(0), capacity_(0) {
        reserve(other.size_);
        for (size_type i = 0; i < other.size_; ++i) data_[i] = other.data_[i];
        size_ = other.size_;
    }

    vector(vector&& other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    ~vector() { delete[] data_; }

    vector& operator=(const vector& other) {
        if (this == &other) return *this;
        reserve(other.size_);
        for (size_type i = 0; i < other.size_; ++i) data_[i] = other.data_[i];
        size_ = other.size_;
        return *this;
    }

    vector& operator=(vector&& other) noexcept {
        if (this == &other) return *this;
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
        return *this;
    }

    void reserve(size_type new_capacity) {
        if (new_capacity > capacity_) grow(new_capacity);
    }

    void resize(size_type new_size) {
        if (new_size > size_) {
            reserve(new_size);
            for (size_type i = size_; i < new_size; ++i) data_[i] = T();
        }
        size_ = new_size;
    }

    void clear() noexcept { size_ = 0; }

    bool empty() const noexcept { return size_ == 0; }
    size_type size() const noexcept { return size_; }
    size_type capacity() const noexcept { return capacity_; }
    T* data() noexcept { return data_; }
    const T* data() const noexcept { return data_; }

    iterator begin() noexcept { return data_; }
    iterator end() noexcept { return data_ + size_; }
    const_iterator begin() const noexcept { return data_; }
    const_iterator end() const noexcept { return data_ + size_; }
    const_iterator cbegin() const noexcept { return data_; }
    const_iterator cend() const noexcept { return data_ + size_; }

    void push_back(const T& value) {
        if (size_ == capacity_) {
            size_type next = capacity_ ? capacity_ * 2 : 8;
            grow(next);
        }
        data_[size_++] = value;
    }

    void pop_back() {
        if (size_ == 0) throw std::out_of_range("mystl::vector::pop_back on empty vector");
        --size_;
    }

    T& operator[](size_type index) { return data_[index]; }
    const T& operator[](size_type index) const { return data_[index]; }

    T& at(size_type index) {
        if (index >= size_) throw std::out_of_range("mystl::vector::at");
        return data_[index];
    }

    const T& at(size_type index) const {
        if (index >= size_) throw std::out_of_range("mystl::vector::at");
        return data_[index];
    }

    T& front() {
        if (empty()) throw std::out_of_range("mystl::vector::front on empty vector");
        return data_[0];
    }

    const T& front() const {
        if (empty()) throw std::out_of_range("mystl::vector::front on empty vector");
        return data_[0];
    }

    T& back() {
        if (empty()) throw std::out_of_range("mystl::vector::back on empty vector");
        return data_[size_ - 1];
    }

    const T& back() const {
        if (empty()) throw std::out_of_range("mystl::vector::back on empty vector");
        return data_[size_ - 1];
    }

    iterator insert(iterator pos, const T& value) {
        size_type index = (pos == data_) ? 0 : static_cast<size_type>(pos - data_);
        if (size_ == capacity_) grow(capacity_ ? capacity_ * 2 : 8);
        for (size_type i = size_; i > index; --i) data_[i] = data_[i - 1];
        data_[index] = value;
        ++size_;
        return data_ + index;
    }

    iterator erase(iterator pos) {
        size_type index = static_cast<size_type>(pos - data_);
        if (index >= size_) throw std::out_of_range("mystl::vector::erase");
        for (size_type i = index; i + 1 < size_; ++i) data_[i] = data_[i + 1];
        --size_;
        return data_ + index;
    }

    void swap(vector& other) noexcept {
        mystl::swap(data_, other.data_);
        mystl::swap(size_, other.size_);
        mystl::swap(capacity_, other.capacity_);
    }
};

}  // namespace mystl

#endif
