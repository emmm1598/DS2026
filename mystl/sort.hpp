#ifndef MYSTL_SORT_HPP
#define MYSTL_SORT_HPP

#include <cstddef>

#include "common.hpp"
#include "vector.hpp"

namespace mystl {

struct sort_statistics {
    unsigned long long comparisons;
    unsigned long long moves;
    sort_statistics() : comparisons(0), moves(0) {}
};

template <class T>
void swap_with_count(vector<T>& data, size_type a, size_type b, sort_statistics& stats) {
    T temporary = data[a];
    data[a] = data[b];
    data[b] = temporary;
    stats.moves += 3;
}

template <class T, class Compare>
void insertion_sort(vector<T>& data, Compare compare, sort_statistics& stats) {
    size_type n = data.size();
    for (size_type i = 1; i < n; ++i) {
        T key = data[i];
        size_type j = i;
        while (j > 0) {
            ++stats.comparisons;
            if (!compare(key, data[j - 1])) break;
            data[j] = data[j - 1];
            ++stats.moves;
            --j;
        }
        data[j] = key;
        ++stats.moves;
    }
}

template <class T, class Compare, class OnGap>
void shell_sort_with_callback(vector<T>& data, Compare compare, sort_statistics& stats,
                              OnGap on_gap) {
    size_type n = data.size();
    size_type gap = 1;
    while (gap * 2 + 1 <= n) gap = gap * 2 + 1;
    while (gap > 0) {
        for (size_type i = gap; i < n; ++i) {
            T key = data[i];
            size_type j = i;
            while (j >= gap) {
                ++stats.comparisons;
                if (!compare(key, data[j - gap])) break;
                data[j] = data[j - gap];
                ++stats.moves;
                j -= gap;
            }
            data[j] = key;
            ++stats.moves;
        }
        on_gap(data, gap);
        if (gap == 1) break;
        gap = (gap - 1) / 2;
    }
}

template <class T, class Compare>
void shell_sort(vector<T>& data, Compare compare, sort_statistics& stats) {
    shell_sort_with_callback(data, compare, stats,
                             [](const vector<T>&, size_type) {});
}

template <class T, class Compare>
void quick_sort_range(vector<T>& data, long long left, long long right,
                      Compare compare, sort_statistics& stats) {
    if (left >= right) return;
    long long middle = left + (right - left) / 2;
    long long a = left, b = middle, c = right;
    if (compare(data[b], data[a])) {
        ++stats.comparisons;
        swap_with_count(data, static_cast<size_type>(a), static_cast<size_type>(b), stats);
    } else {
        ++stats.comparisons;
    }
    if (compare(data[c], data[b])) {
        ++stats.comparisons;
        swap_with_count(data, static_cast<size_type>(b), static_cast<size_type>(c), stats);
    } else {
        ++stats.comparisons;
    }
    if (compare(data[b], data[a])) {
        ++stats.comparisons;
        swap_with_count(data, static_cast<size_type>(a), static_cast<size_type>(b), stats);
    } else {
        ++stats.comparisons;
    }
    T pivot = data[middle];
    long long i = left;
    long long j = right;
    while (i <= j) {
        while (i <= right) {
            ++stats.comparisons;
            if (!compare(data[static_cast<size_type>(i)], pivot)) break;
            ++i;
        }
        while (j >= left) {
            ++stats.comparisons;
            if (!compare(pivot, data[static_cast<size_type>(j)])) break;
            --j;
        }
        if (i <= j) {
            swap_with_count(data, static_cast<size_type>(i), static_cast<size_type>(j), stats);
            ++i;
            --j;
        }
    }
    if (left < j) quick_sort_range(data, left, j, compare, stats);
    if (i < right) quick_sort_range(data, i, right, compare, stats);
}

template <class T, class Compare>
void quick_sort(vector<T>& data, Compare compare, sort_statistics& stats) {
    if (data.size() > 1) {
        quick_sort_range(data, 0, static_cast<long long>(data.size()) - 1, compare, stats);
    }
}

template <class T, class Compare>
void merge_range(vector<T>& data, vector<T>& buffer, long long left, long long right,
                 Compare compare, sort_statistics& stats) {
    if (left >= right) return;
    long long middle = left + (right - left) / 2;
    merge_range(data, buffer, left, middle, compare, stats);
    merge_range(data, buffer, middle + 1, right, compare, stats);
    long long i = left, j = middle + 1, k = left;
    while (i <= middle && j <= right) {
        ++stats.comparisons;
        if (compare(data[static_cast<size_type>(j)], data[static_cast<size_type>(i)])) {
            buffer[static_cast<size_type>(k)] = data[static_cast<size_type>(j)];
            ++j;
        } else {
            buffer[static_cast<size_type>(k)] = data[static_cast<size_type>(i)];
            ++i;
        }
        ++stats.moves;
        ++k;
    }
    while (i <= middle) {
        buffer[static_cast<size_type>(k)] = data[static_cast<size_type>(i)];
        ++i;
        ++k;
        ++stats.moves;
    }
    while (j <= right) {
        buffer[static_cast<size_type>(k)] = data[static_cast<size_type>(j)];
        ++j;
        ++k;
        ++stats.moves;
    }
    for (long long p = left; p <= right; ++p) {
        data[static_cast<size_type>(p)] = buffer[static_cast<size_type>(p)];
        ++stats.moves;
    }
}

template <class T, class Compare>
void merge_sort(vector<T>& data, Compare compare, sort_statistics& stats) {
    if (data.size() > 1) {
        vector<T> buffer(data.size());
        merge_range(data, buffer, 0, static_cast<long long>(data.size()) - 1, compare, stats);
    }
}

template <class T, class Compare>
void heap_sift_down(vector<T>& data, size_type root, size_type end,
                    Compare compare, sort_statistics& stats) {
    while (root * 2 + 1 <= end) {
        size_type child = root * 2 + 1;
        if (child + 1 <= end) {
            ++stats.comparisons;
            if (compare(data[child], data[child + 1])) ++child;
        }
        ++stats.comparisons;
        if (!compare(data[root], data[child])) break;
        swap_with_count(data, root, child, stats);
        root = child;
    }
}

template <class T, class Compare>
void heap_sort(vector<T>& data, Compare compare, sort_statistics& stats) {
    size_type n = data.size();
    if (n < 2) return;
    for (size_type i = n / 2; i > 0; --i) {
        heap_sift_down(data, i - 1, n - 1, compare, stats);
    }
    for (size_type end = n; end > 1; --end) {
        swap_with_count(data, 0, end - 1, stats);
        heap_sift_down(data, 0, end - 2, compare, stats);
    }
}

}  // namespace mystl

#endif
