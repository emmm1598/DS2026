#include <iostream>

#include "avl_tree.hpp"
#include "b_tree.hpp"
#include "binary_tree.hpp"
#include "bitmap.hpp"
#include "bst.hpp"
#include "graph.hpp"
#include "hash_table.hpp"
#include "leftist_heap.hpp"
#include "list.hpp"
#include "priority_queue.hpp"
#include "queue.hpp"
#include "red_black_tree.hpp"
#include "skip_list.hpp"
#include "sort.hpp"
#include "splay_tree.hpp"
#include "stack.hpp"
#include "vector.hpp"

int main() {
    mystl::vector<int> values;
    for (int i = 5; i > 0; --i) values.push_back(i);
    mystl::sort_statistics stats;
    mystl::heap_sort(values, mystl::less<int>(), stats);
    for (mystl::size_type i = 0; i < values.size(); ++i) std::cout << values[i] << ' ';
    std::cout << '\n';

    mystl::bst<int> bst;
    mystl::avl_tree<int> avl;
    mystl::splay_tree<int> splay;
    mystl::red_black_tree<int> rb;
    mystl::b_tree<int> bt;
    for (int i = 0; i < 100; ++i) {
        bst.insert(i * 3 % 100);
        avl.insert(i * 7 % 100);
        splay.insert(i * 11 % 100);
        rb.insert(i * 13 % 100);
        bt.insert(i * 17 % 100);
    }
    for (int i = 0; i < 100; ++i) {
        if (!bst.contains(i) || !avl.contains(i) || !splay.contains(i) || !rb.contains(i) || !bt.contains(i)) {
            std::cout << "tree insert failed\n";
            return 1;
        }
    }
    for (int i = 0; i < 100; i += 2) {
        bst.erase(i);
        avl.erase(i);
        splay.erase(i);
        rb.erase(i);
        bt.erase(i);
    }
    for (int i = 0; i < 100; ++i) {
        bool expected = (i % 2 == 1);
        if (bst.contains(i) != expected || avl.contains(i) != expected ||
            splay.contains(i) != expected || rb.contains(i) != expected || bt.contains(i) != expected) {
            std::cout << "tree erase failed at " << i << '\n';
            return 1;
        }
    }
    std::cout << "structures ok\n";
    return 0;
}
