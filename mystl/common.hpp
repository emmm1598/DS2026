#ifndef MYSTL_COMMON_HPP
#define MYSTL_COMMON_HPP

#include <cstddef>

namespace mystl {

using size_type = std::size_t;

template <class T>
void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T>
struct less {
    bool operator()(const T& a, const T& b) const { return a < b; }
};

}  // namespace mystl

#endif
