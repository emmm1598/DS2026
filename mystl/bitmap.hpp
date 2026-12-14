#ifndef MYSTL_BITMAP_HPP
#define MYSTL_BITMAP_HPP

#include <cstddef>
#include <stdexcept>

#include "vector.hpp"

namespace mystl {

class bitmap {
private:
    vector<unsigned char> bytes_;
    size_type bit_count_;

public:
    bitmap() : bit_count_(0) {}

    void clear() noexcept {
        bytes_.clear();
        bit_count_ = 0;
    }

    size_type size() const noexcept { return bit_count_; }
    bool empty() const noexcept { return bit_count_ == 0; }

    void push_bit(bool value) {
        if (bit_count_ % 8 == 0) bytes_.push_back(0);
        if (value) bytes_[bit_count_ / 8] |= static_cast<unsigned char>(1u << (bit_count_ % 8));
        ++bit_count_;
    }

    void set(size_type index, bool value) {
        if (index >= bit_count_) throw std::out_of_range("mystl::bitmap::set");
        unsigned char mask = static_cast<unsigned char>(1u << (index % 8));
        if (value) bytes_[index / 8] |= mask;
        else bytes_[index / 8] &= static_cast<unsigned char>(~mask);
    }

    bool get(size_type index) const {
        if (index >= bit_count_) throw std::out_of_range("mystl::bitmap::get");
        return (bytes_[index / 8] & static_cast<unsigned char>(1u << (index % 8))) != 0;
    }

    bool test(size_type index) const { return get(index); }

    size_type count() const noexcept {
        size_type total = 0;
        for (size_type i = 0; i < bit_count_; ++i) {
            if (get(i)) ++total;
        }
        return total;
    }
};

}  // namespace mystl

#endif
