#ifndef MYSTL_BST_HPP
#define MYSTL_BST_HPP

#include <cstddef>

#include "vector.hpp"

namespace mystl {

template <class Key>
class binary_search_tree {
private:
    struct node {
        Key key;
        node* left;
        node* right;
        explicit node(const Key& k) : key(k), left(nullptr), right(nullptr) {}
    };

    node* root_;
    size_type size_;

    node* insert_node(node* current, const Key& key, bool& inserted) {
        if (!current) {
            inserted = true;
            ++size_;
            return new node(key);
        }
        if (key < current->key) current->left = insert_node(current->left, key, inserted);
        else if (current->key < key) current->right = insert_node(current->right, key, inserted);
        else inserted = false;
        return current;
    }

    node* minimum_node(node* current) const {
        while (current && current->left) current = current->left;
        return current;
    }

    node* erase_min(node* current) {
        if (!current->left) {
            node* next = current->right;
            delete current;
            return next;
        }
        current->left = erase_min(current->left);
        return current;
    }

    node* erase_node(node* current, const Key& key, bool& removed) {
        if (!current) return nullptr;
        if (key < current->key) {
            current->left = erase_node(current->left, key, removed);
            return current;
        }
        if (current->key < key) {
            current->right = erase_node(current->right, key, removed);
            return current;
        }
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
        node* successor = minimum_node(current->right);
        current->key = successor->key;
        current->right = erase_min(current->right);
        return current;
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

    size_type height(node* current) const {
        if (!current) return 0;
        size_type left = height(current->left);
        size_type right = height(current->right);
        return 1 + (left > right ? left : right);
    }

public:
    binary_search_tree() : root_(nullptr), size_(0) {}
    binary_search_tree(const binary_search_tree&) = delete;
    binary_search_tree& operator=(const binary_search_tree&) = delete;
    ~binary_search_tree() { clear(); }

    bool empty() const noexcept { return size_ == 0; }
    size_type size() const noexcept { return size_; }
    size_type height() const { return height(root_); }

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

template <class Key>
using bst = binary_search_tree<Key>;

}  // namespace mystl

#endif
