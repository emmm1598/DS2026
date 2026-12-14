#ifndef MYSTL_AVL_TREE_HPP
#define MYSTL_AVL_TREE_HPP

#include <cstddef>

#include "vector.hpp"

namespace mystl {

template <class Key>
class avl_tree {
private:
    struct node {
        Key key;
        int height;
        node* left;
        node* right;
        explicit node(const Key& k) : key(k), height(1), left(nullptr), right(nullptr) {}
    };

    node* root_;
    size_type size_;

    static int node_height(node* current) { return current ? current->height : 0; }

    static void update(node* current) {
        int left = node_height(current->left);
        int right = node_height(current->right);
        current->height = 1 + (left > right ? left : right);
    }

    static int balance_factor(node* current) {
        return current ? node_height(current->left) - node_height(current->right) : 0;
    }

    static node* rotate_right(node* y) {
        node* x = y->left;
        y->left = x->right;
        x->right = y;
        update(y);
        update(x);
        return x;
    }

    static node* rotate_left(node* x) {
        node* y = x->right;
        x->right = y->left;
        y->left = x;
        update(x);
        update(y);
        return y;
    }

    static node* rebalance(node* current) {
        update(current);
        int bf = balance_factor(current);
        if (bf > 1) {
            if (balance_factor(current->left) < 0) current->left = rotate_left(current->left);
            return rotate_right(current);
        }
        if (bf < -1) {
            if (balance_factor(current->right) > 0) current->right = rotate_right(current->right);
            return rotate_left(current);
        }
        return current;
    }

    node* insert_node(node* current, const Key& key, bool& inserted) {
        if (!current) {
            inserted = true;
            ++size_;
            return new node(key);
        }
        if (key < current->key) current->left = insert_node(current->left, key, inserted);
        else if (current->key < key) current->right = insert_node(current->right, key, inserted);
        else {
            inserted = false;
            return current;
        }
        return rebalance(current);
    }

    node* erase_min(node* current) {
        if (!current->left) {
            node* next = current->right;
            delete current;
            return next;
        }
        current->left = erase_min(current->left);
        return rebalance(current);
    }

    node* erase_node(node* current, const Key& key, bool& removed) {
        if (!current) return nullptr;
        if (key < current->key) current->left = erase_node(current->left, key, removed);
        else if (current->key < key) current->right = erase_node(current->right, key, removed);
        else {
            removed = true;
            if (!current->left) {
                node* next = current->right;
                delete current;
                return next;
            }
            if (!current->right) {
                node* next = current->left;
                delete current;
                return next;
            }
            node* successor = current->right;
            while (successor->left) successor = successor->left;
            current->key = successor->key;
            current->right = erase_min(current->right);
        }
        return rebalance(current);
    }

    void destroy(node* current) {
        if (!current) return;
        destroy(current->left);
        destroy(current->right);
        delete current;
    }

    void inorder(node* current, vector<Key>& out) const {
        if (!current) return;
        inorder(current->left, out);
        out.push_back(current->key);
        inorder(current->right, out);
    }

public:
    avl_tree() : root_(nullptr), size_(0) {}
    avl_tree(const avl_tree&) = delete;
    avl_tree& operator=(const avl_tree&) = delete;
    ~avl_tree() { clear(); }

    bool empty() const noexcept { return size_ == 0; }
    size_type size() const noexcept { return size_; }
    int height() const { return node_height(root_); }

    bool insert(const Key& key) {
        bool inserted = false;
        root_ = insert_node(root_, key, inserted);
        return inserted;
    }

    bool contains(const Key& key) const {
        node* current = root_;
        while (current) {
            if (key < current->key) current = current->left;
            else if (current->key < key) current = current->right;
            else return true;
        }
        return false;
    }

    bool erase(const Key& key) {
        bool removed = false;
        root_ = erase_node(root_, key, removed);
        if (removed && size_ > 0) --size_;
        return removed;
    }

    vector<Key> inorder() const {
        vector<Key> out;
        inorder(root_, out);
        return out;
    }

    void clear() noexcept {
        destroy(root_);
        root_ = nullptr;
        size_ = 0;
    }
};

}  // namespace mystl

#endif
