#ifndef MYSTL_LIST_HPP
#define MYSTL_LIST_HPP

#include <cstddef>
#include <stdexcept>

#include "common.hpp"

namespace mystl {

template <class T>
class list {
private:
    struct node {
        T value;
        node* prev;
        node* next;
        explicit node(const T& v) : value(v), prev(nullptr), next(nullptr) {}
    };

public:
    class iterator {
    private:
        node* current_;
        friend class list;
    public:
        explicit iterator(node* current = nullptr) : current_(current) {}
        T& operator*() const { return current_->value; }
        T* operator->() const { return &current_->value; }
        iterator& operator++() { current_ = current_->next; return *this; }
        iterator operator++(int) { iterator tmp(*this); ++(*this); return tmp; }
        iterator& operator--() { current_ = current_->prev; return *this; }
        iterator operator--(int) { iterator tmp(*this); --(*this); return tmp; }
        bool operator==(const iterator& other) const { return current_ == other.current_; }
        bool operator!=(const iterator& other) const { return current_ != other.current_; }
    };

    class const_iterator {
    private:
        const node* current_;
        friend class list;
    public:
        explicit const_iterator(const node* current = nullptr) : current_(current) {}
        const T& operator*() const { return current_->value; }
        const T* operator->() const { return &current_->value; }
        const_iterator& operator++() { current_ = current_->next; return *this; }
        const_iterator operator++(int) { const_iterator tmp(*this); ++(*this); return tmp; }
        const_iterator& operator--() { current_ = current_->prev; return *this; }
        const_iterator operator--(int) { const_iterator tmp(*this); --(*this); return tmp; }
        bool operator==(const const_iterator& other) const { return current_ == other.current_; }
        bool operator!=(const const_iterator& other) const { return current_ != other.current_; }
    };

    using size_type = mystl::size_type;

private:
    node* head_;
    size_type size_;

    node* link_before(node* pos, const T& value) {
        node* item = new node(value);
        item->prev = pos->prev;
        item->next = pos;
        pos->prev->next = item;
        pos->prev = item;
        ++size_;
        return item;
    }

public:
    list() : head_(new node(T())), size_(0) {
        head_->prev = head_;
        head_->next = head_;
    }

    list(const list& other) : head_(new node(T())), size_(0) {
        head_->prev = head_;
        head_->next = head_;
        for (node* p = other.head_->next; p != other.head_; p = p->next) push_back(p->value);
    }

    list(list&& other) noexcept : head_(other.head_), size_(other.size_) {
        other.head_ = new node(T());
        other.head_->prev = other.head_;
        other.head_->next = other.head_;
        other.size_ = 0;
    }

    ~list() { clear(); delete head_; }

    list& operator=(const list& other) {
        if (this == &other) return *this;
        clear();
        for (node* p = other.head_->next; p != other.head_; p = p->next) push_back(p->value);
        return *this;
    }

    list& operator=(list&& other) noexcept {
        if (this == &other) return *this;
        clear();
        delete head_;
        head_ = other.head_;
        size_ = other.size_;
        other.head_ = new node(T());
        other.head_->prev = other.head_;
        other.head_->next = other.head_;
        other.size_ = 0;
        return *this;
    }

    bool empty() const noexcept { return size_ == 0; }
    size_type size() const noexcept { return size_; }

    iterator begin() noexcept { return iterator(head_->next); }
    iterator end() noexcept { return iterator(head_); }
    const_iterator begin() const noexcept { return const_iterator(head_->next); }
    const_iterator end() const noexcept { return const_iterator(head_); }

    T& front() {
        if (empty()) throw std::out_of_range("mystl::list::front on empty list");
        return head_->next->value;
    }

    const T& front() const {
        if (empty()) throw std::out_of_range("mystl::list::front on empty list");
        return head_->next->value;
    }

    T& back() {
        if (empty()) throw std::out_of_range("mystl::list::back on empty list");
        return head_->prev->value;
    }

    const T& back() const {
        if (empty()) throw std::out_of_range("mystl::list::back on empty list");
        return head_->prev->value;
    }

    void push_back(const T& value) { link_before(head_, value); }
    void push_front(const T& value) { link_before(head_->next, value); }

    void pop_back() {
        if (empty()) throw std::out_of_range("mystl::list::pop_back on empty list");
        erase(iterator(head_->prev));
    }

    void pop_front() {
        if (empty()) throw std::out_of_range("mystl::list::pop_front on empty list");
        erase(iterator(head_->next));
    }

    iterator insert(iterator pos, const T& value) { return iterator(link_before(pos.current_, value)); }

    iterator erase(iterator pos) {
        if (pos.current_ == head_) throw std::out_of_range("mystl::list::erase end");
        node* target = pos.current_;
        target->prev->next = target->next;
        target->next->prev = target->prev;
        iterator result(target->next);
        delete target;
        --size_;
        return result;
    }

    void clear() noexcept {
        node* p = head_->next;
        while (p != head_) {
            node* next = p->next;
            delete p;
            p = next;
        }
        head_->next = head_;
        head_->prev = head_;
        size_ = 0;
    }

    void reverse() noexcept {
        if (size_ < 2) return;
        node* stop = head_;
        node* p = head_->next;
        while (p != stop) {
            node* next = p->next;
            mystl::swap(p->next, p->prev);
            p = next;
        }
        mystl::swap(head_->next, head_->prev);
    }
};

}  // namespace mystl

#endif
