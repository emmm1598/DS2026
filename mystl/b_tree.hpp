#ifndef MYSTL_B_TREE_HPP
#define MYSTL_B_TREE_HPP

#include <cstddef>
#include <stdexcept>

#include "vector.hpp"

namespace mystl {

template <class Key>
class b_tree {
private:
    struct node {
        vector<Key> keys;
        vector<node*> children;
        bool leaf;
        explicit node(bool is_leaf) : leaf(is_leaf) {}
    };

    node* root_;
    int t_;
    size_type size_;

    bool contains(node* current, const Key& key) const {
        size_type index = 0;
        while (index < current->keys.size() && key > current->keys[index]) ++index;
        if (index < current->keys.size() && !(key < current->keys[index]) && !(current->keys[index] < key)) {
            return true;
        }
        if (current->leaf) return false;
        return contains(current->children[index], key);
    }

    void split_child(node* parent, size_type index) {
        node* full = parent->children[index];
        node* right = new node(full->leaf);
        size_type minimum_keys = static_cast<size_type>(t_ - 1);
        for (size_type i = 0; i < minimum_keys; ++i) {
            right->keys.push_back(full->keys[i + static_cast<size_type>(t_)]);
        }
        if (!full->leaf) {
            for (size_type i = 0; i < static_cast<size_type>(t_); ++i) {
                right->children.push_back(full->children[i + static_cast<size_type>(t_)]);
            }
        }
        Key middle = full->keys[static_cast<size_type>(t_ - 1)];
        parent->keys.insert(parent->keys.begin() + index, middle);
        parent->children.insert(parent->children.begin() + index + 1, right);
        full->keys.resize(minimum_keys);
        if (!full->leaf) full->children.resize(static_cast<size_type>(t_));
    }

    void insert_nonfull(node* current, const Key& key) {
        if (current->leaf) {
            size_type position = 0;
            while (position < current->keys.size() && current->keys[position] < key) ++position;
            size_type count = current->keys.size();
            current->keys.push_back(key);
            for (size_type i = count; i > position; --i) {
                current->keys[i] = current->keys[i - 1];
            }
            current->keys[position] = key;
            ++size_;
            return;
        }
        int index = static_cast<int>(current->keys.size()) - 1;
        while (index >= 0 && key < current->keys[static_cast<size_type>(index)]) --index;
        ++index;
        size_type child_index = static_cast<size_type>(index);
        if (current->children[child_index]->keys.size() == static_cast<size_type>(2 * t_ - 1)) {
            split_child(current, child_index);
            if (key > current->keys[child_index]) ++child_index;
        }
        insert_nonfull(current->children[child_index], key);
    }

    Key minimum_key(node* current) const {
        while (!current->leaf) current = current->children[0];
        return current->keys[0];
    }

    Key maximum_key(node* current) const {
        while (!current->leaf) current = current->children[current->children.size() - 1];
        return current->keys[current->keys.size() - 1];
    }

    void borrow_from_left(node* parent, size_type index) {
        node* child = parent->children[index];
        node* left = parent->children[index - 1];
        child->keys.insert(child->keys.begin(), parent->keys[index - 1]);
        parent->keys[index - 1] = left->keys[left->keys.size() - 1];
        left->keys.pop_back();
        if (!left->leaf) {
            child->children.insert(child->children.begin(), left->children[left->children.size() - 1]);
            left->children.pop_back();
        }
    }

    void borrow_from_right(node* parent, size_type index) {
        node* child = parent->children[index];
        node* right = parent->children[index + 1];
        child->keys.push_back(parent->keys[index]);
        parent->keys[index] = right->keys[0];
        right->keys.erase(right->keys.begin());
        if (!right->leaf) {
            child->children.push_back(right->children[0]);
            right->children.erase(right->children.begin());
        }
    }

    void merge_children(node* parent, size_type index) {
        node* left = parent->children[index];
        node* right = parent->children[index + 1];
        left->keys.push_back(parent->keys[index]);
        for (size_type i = 0; i < right->keys.size(); ++i) left->keys.push_back(right->keys[i]);
        for (size_type i = 0; i < right->children.size(); ++i) left->children.push_back(right->children[i]);
        parent->keys.erase(parent->keys.begin() + index);
        parent->children.erase(parent->children.begin() + index + 1);
        delete right;
    }

    void remove_from_internal(node* current, size_type index) {
        Key key = current->keys[index];
        node* left = current->children[index];
        node* right = current->children[index + 1];
        if (left->keys.size() >= static_cast<size_type>(t_)) {
            Key predecessor = maximum_key(left);
            current->keys[index] = predecessor;
            remove(left, predecessor);
        } else if (right->keys.size() >= static_cast<size_type>(t_)) {
            Key successor = minimum_key(right);
            current->keys[index] = successor;
            remove(right, successor);
        } else {
            merge_children(current, index);
            remove(left, key);
        }
    }

    bool remove(node* current, const Key& key) {
        size_type index = 0;
        while (index < current->keys.size() && key > current->keys[index]) ++index;
        if (index < current->keys.size() && !(key < current->keys[index]) && !(current->keys[index] < key)) {
            if (current->leaf) {
                current->keys.erase(current->keys.begin() + index);
                --size_;
                return true;
            }
            remove_from_internal(current, index);
            return true;
        }
        if (current->leaf) return false;
        size_type child_index = index;
        if (current->children[child_index]->keys.size() < static_cast<size_type>(t_)) {
            if (child_index > 0 && current->children[child_index - 1]->keys.size() >= static_cast<size_type>(t_)) {
                borrow_from_left(current, child_index);
            } else if (child_index < current->keys.size() &&
                       current->children[child_index + 1]->keys.size() >= static_cast<size_type>(t_)) {
                borrow_from_right(current, child_index);
            } else if (child_index < current->keys.size()) {
                merge_children(current, child_index);
            } else {
                merge_children(current, child_index - 1);
                --child_index;
            }
        }
        return remove(current->children[child_index], key);
    }

    void destroy(node* current) {
        if (!current) return;
        for (size_type i = 0; i < current->children.size(); ++i) destroy(current->children[i]);
        delete current;
    }

    void inorder(node* current, vector<Key>& out) const {
        size_type i = 0;
        for (; i < current->keys.size(); ++i) {
            if (!current->leaf) inorder(current->children[i], out);
            out.push_back(current->keys[i]);
        }
        if (!current->leaf) inorder(current->children[i], out);
    }

public:
    explicit b_tree(int t = 3) : root_(new node(true)), t_(t < 2 ? 2 : t), size_(0) {}
    b_tree(const b_tree&) = delete;
    b_tree& operator=(const b_tree&) = delete;

    ~b_tree() { destroy(root_); }

    bool empty() const noexcept { return size_ == 0; }
    size_type size() const noexcept { return size_; }

    bool insert(const Key& key) {
        if (contains(root_, key)) return false;
        if (root_->keys.size() == static_cast<size_type>(2 * t_ - 1)) {
            node* new_root = new node(false);
            new_root->children.push_back(root_);
            root_ = new_root;
            split_child(root_, 0);
        }
        insert_nonfull(root_, key);
        return true;
    }

    bool contains(const Key& key) const { return contains(root_, key); }

    bool erase(const Key& key) {
        if (!remove(root_, key)) return false;
        if (!root_->leaf && root_->keys.empty() && root_->children.size() == 1) {
            node* old = root_;
            root_ = old->children[0];
            delete old;
        }
        return true;
    }

    vector<Key> inorder() const {
        vector<Key> out;
        inorder(root_, out);
        return out;
    }

    void clear() noexcept {
        destroy(root_);
        root_ = new node(true);
        size_ = 0;
    }
};

}  // namespace mystl

#endif
