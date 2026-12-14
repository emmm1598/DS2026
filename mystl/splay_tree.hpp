#ifndef MYSTL_SPLAY_TREE_HPP
#define MYSTL_SPLAY_TREE_HPP

#include <cstddef>

#include "vector.hpp"

namespace mystl {

template <class Key>
class splay_tree {
private:
    struct node {
        Key key;
        node* left;
        node* right;
        node* parent;
        explicit node(const Key& k) : key(k), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    node* root_;
    size_type size_;

    void rotate(node* x) {
        node* p = x->parent;
        node* g = p->parent;
        if (!g) root_ = x;
        else if (p == g->left) g->left = x;
        else g->right = x;
        x->parent = g;
        if (x == p->left) {
            p->left = x->right;
            if (x->right) x->right->parent = p;
            x->right = p;
            p->parent = x;
        } else {
            p->right = x->left;
            if (x->left) x->left->parent = p;
            x->left = p;
            p->parent = x;
        }
    }

    void splay(node* x) {
        while (x->parent) {
            node* p = x->parent;
            node* g = p->parent;
            if (!g) {
                rotate(x);
            } else if ((x == p->left) == (p == g->left)) {
                rotate(p);
                rotate(x);
            } else {
                rotate(x);
                rotate(x);
            }
        }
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
    splay_tree() : root_(nullptr), size_(0) {}
    splay_tree(const splay_tree&) = delete;
    splay_tree& operator=(const splay_tree&) = delete;
    ~splay_tree() { clear(); }

    bool empty() const noexcept { return size_ == 0; }
    size_type size() const noexcept { return size_; }
    size_type height() const { return height(root_); }

    bool contains(const Key& key) {
        node* current = root_;
        while (current) {
            if (key < current->key) current = current->left;
            else if (current->key < key) current = current->right;
            else {
                splay(current);
                return true;
            }
        }
        return false;
    }

    bool insert(const Key& key) {
        node* parent = nullptr;
        node* current = root_;
        while (current) {
            parent = current;
            if (key < current->key) current = current->left;
            else if (current->key < key) current = current->right;
            else {
                splay(current);
                return false;
            }
        }
        node* item = new node(key);
        item->parent = parent;
        if (!parent) root_ = item;
        else if (key < parent->key) parent->left = item;
        else parent->right = item;
        ++size_;
        splay(item);
        return true;
    }

    bool erase(const Key& key) {
        node* current = root_;
        while (current) {
            if (key < current->key) current = current->left;
            else if (current->key < key) current = current->right;
            else break;
        }
        if (!current) return false;
        splay(current);
        node* old = root_;
        node* left = old->left;
        node* right = old->right;
        if (left) left->parent = nullptr;
        if (right) right->parent = nullptr;
        if (!left) {
            root_ = right;
        } else {
            root_ = left;
            node* maximum = left;
            while (maximum->right) maximum = maximum->right;
            maximum->right = right;
            if (right) right->parent = maximum;
        }
        delete old;
        --size_;
        return true;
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
