#ifndef MYSTL_BINARY_TREE_HPP
#define MYSTL_BINARY_TREE_HPP

#include <cstddef>

#include "queue.hpp"
#include "vector.hpp"

namespace mystl {

template <class T>
class binary_tree {
public:
    struct node {
        T value;
        node* left;
        node* right;
        node* parent;
        explicit node(const T& v) : value(v), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    using size_type = mystl::size_type;

private:
    node* root_;
    size_type size_;

    void destroy(node* current) {
        if (!current) return;
        destroy(current->left);
        destroy(current->right);
        delete current;
    }

    void preorder(node* current, vector<T>& out) const {
        if (!current) return;
        out.push_back(current->value);
        preorder(current->left, out);
        preorder(current->right, out);
    }

    void inorder(node* current, vector<T>& out) const {
        if (!current) return;
        inorder(current->left, out);
        out.push_back(current->value);
        inorder(current->right, out);
    }

    void postorder(node* current, vector<T>& out) const {
        if (!current) return;
        postorder(current->left, out);
        postorder(current->right, out);
        out.push_back(current->value);
    }

    size_type height(node* current) const {
        if (!current) return 0;
        size_type left = height(current->left);
        size_type right = height(current->right);
        return 1 + (left > right ? left : right);
    }

    size_type leaves(node* current) const {
        if (!current) return 0;
        if (!current->left && !current->right) return 1;
        return leaves(current->left) + leaves(current->right);
    }

public:
    binary_tree() : root_(nullptr), size_(0) {}
    binary_tree(const binary_tree&) = delete;
    binary_tree& operator=(const binary_tree&) = delete;
    ~binary_tree() { clear(); }

    bool empty() const noexcept { return root_ == nullptr; }
    size_type size() const noexcept { return size_; }
    node* root() const noexcept { return root_; }
    void set_root(node* value) noexcept { root_ = value; }

    node* create_node(const T& value) {
        node* item = new node(value);
        ++size_;
        return item;
    }

    void set_left(node* parent, node* child) {
        if (parent) {
            parent->left = child;
            if (child) child->parent = parent;
        }
    }

    void set_right(node* parent, node* child) {
        if (parent) {
            parent->right = child;
            if (child) child->parent = parent;
        }
    }

    void clear() noexcept {
        destroy(root_);
        root_ = nullptr;
        size_ = 0;
    }

    size_type height() const { return height(root_); }
    size_type leaf_count() const { return leaves(root_); }

    vector<T> preorder() const {
        vector<T> out;
        preorder(root_, out);
        return out;
    }

    vector<T> inorder() const {
        vector<T> out;
        inorder(root_, out);
        return out;
    }

    vector<T> postorder() const {
        vector<T> out;
        postorder(root_, out);
        return out;
    }

    vector<T> level_order() const {
        vector<T> out;
        if (!root_) return out;
        mystl::queue<node*> pending;
        pending.push(root_);
        while (!pending.empty()) {
            node* current = pending.front();
            pending.pop();
            out.push_back(current->value);
            if (current->left) pending.push(current->left);
            if (current->right) pending.push(current->right);
        }
        return out;
    }
};

}  // namespace mystl

#endif
