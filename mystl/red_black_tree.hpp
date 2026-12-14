#ifndef MYSTL_RED_BLACK_TREE_HPP
#define MYSTL_RED_BLACK_TREE_HPP

#include <cstddef>

#include "vector.hpp"

namespace mystl {

template <class Key>
class red_black_tree {
private:
    struct node {
        Key key;
        bool red;
        node* left;
        node* right;
        node* parent;
        node(const Key& k, bool is_red)
            : key(k), red(is_red), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    node* root_;
    node* nil_;
    size_type size_;

    bool is_red(node* current) const { return current != nil_ && current->red; }

    void rotate_left(node* x) {
        node* y = x->right;
        x->right = y->left;
        if (y->left != nil_) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nil_) root_ = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rotate_right(node* y) {
        node* x = y->left;
        y->left = x->right;
        if (x->right != nil_) x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == nil_) root_ = x;
        else if (y == y->parent->left) y->parent->left = x;
        else y->parent->right = x;
        x->right = y;
        y->parent = x;
    }

    void insert_fixup(node* z) {
        while (z->parent->red) {
            if (z->parent == z->parent->parent->left) {
                node* y = z->parent->parent->right;
                if (y->red) {
                    z->parent->red = false;
                    y->red = false;
                    z->parent->parent->red = true;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotate_left(z);
                    }
                    z->parent->red = false;
                    z->parent->parent->red = true;
                    rotate_right(z->parent->parent);
                }
            } else {
                node* y = z->parent->parent->left;
                if (y->red) {
                    z->parent->red = false;
                    y->red = false;
                    z->parent->parent->red = true;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotate_right(z);
                    }
                    z->parent->red = false;
                    z->parent->parent->red = true;
                    rotate_left(z->parent->parent);
                }
            }
        }
        root_->red = false;
    }

    void transplant(node* u, node* v) {
        if (u->parent == nil_) root_ = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;
    }

    node* minimum(node* current) const {
        while (current->left != nil_) current = current->left;
        return current;
    }

    void erase_fixup(node* x) {
        while (x != root_ && !x->red) {
            if (x == x->parent->left) {
                node* w = x->parent->right;
                if (w == nil_) {
                    x = x->parent;
                    continue;
                }
                if (w->red) {
                    w->red = false;
                    x->parent->red = true;
                    rotate_left(x->parent);
                    w = x->parent->right;
                }
                if (!w->left->red && !w->right->red) {
                    w->red = true;
                    x = x->parent;
                } else {
                    if (!w->right->red) {
                        w->left->red = false;
                        w->red = true;
                        rotate_right(w);
                        w = x->parent->right;
                    }
                    w->red = x->parent->red;
                    x->parent->red = false;
                    w->right->red = false;
                    rotate_left(x->parent);
                    x = root_;
                }
            } else {
                node* w = x->parent->left;
                if (w == nil_) {
                    x = x->parent;
                    continue;
                }
                if (w->red) {
                    w->red = false;
                    x->parent->red = true;
                    rotate_right(x->parent);
                    w = x->parent->left;
                }
                if (!w->left->red && !w->right->red) {
                    w->red = true;
                    x = x->parent;
                } else {
                    if (!w->left->red) {
                        w->right->red = false;
                        w->red = true;
                        rotate_left(w);
                        w = x->parent->left;
                    }
                    w->red = x->parent->red;
                    x->parent->red = false;
                    w->left->red = false;
                    rotate_right(x->parent);
                    x = root_;
                }
            }
        }
        x->red = false;
    }

    void destroy(node* current) {
        if (current == nil_) return;
        destroy(current->left);
        destroy(current->right);
        delete current;
    }

    void inorder(node* current, vector<Key>& out) const {
        if (current == nil_) return;
        inorder(current->left, out);
        out.push_back(current->key);
        inorder(current->right, out);
    }

public:
    red_black_tree() : root_(nullptr), nil_(nullptr), size_(0) {
        nil_ = new node(Key(), false);
        nil_->left = nil_;
        nil_->right = nil_;
        nil_->parent = nil_;
        root_ = nil_;
    }

    red_black_tree(const red_black_tree&) = delete;
    red_black_tree& operator=(const red_black_tree&) = delete;

    ~red_black_tree() {
        destroy(root_);
        delete nil_;
    }

    bool empty() const noexcept { return size_ == 0; }
    size_type size() const noexcept { return size_; }

    bool insert(const Key& key) {
        node* parent = nil_;
        node* current = root_;
        while (current != nil_) {
            parent = current;
            if (key < current->key) current = current->left;
            else if (current->key < key) current = current->right;
            else return false;
        }
        node* item = new node(key, true);
        item->left = item->right = item->parent = nil_;
        item->parent = parent;
        if (parent == nil_) root_ = item;
        else if (key < parent->key) parent->left = item;
        else parent->right = item;
        ++size_;
        insert_fixup(item);
        return true;
    }

    bool contains(const Key& key) const {
        node* current = root_;
        while (current != nil_) {
            if (key < current->key) current = current->left;
            else if (current->key < key) current = current->right;
            else return true;
        }
        return false;
    }

    bool erase(const Key& key) {
        node* z = root_;
        while (z != nil_) {
            if (key < z->key) z = z->left;
            else if (z->key < key) z = z->right;
            else break;
        }
        if (z == nil_) return false;
        node* y = z;
        bool y_red = y->red;
        node* x = nil_;
        if (z->left == nil_) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == nil_) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            y_red = y->red;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->red = z->red;
        }
        delete z;
        --size_;
        if (!y_red) erase_fixup(x);
        return true;
    }

    vector<Key> inorder() const {
        vector<Key> out;
        inorder(root_, out);
        return out;
    }
};

}  // namespace mystl

#endif
