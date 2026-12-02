#pragma once

#include <cstddef>
#include <iterator>
#include <memory>

namespace container_internal {

template <typename T>
struct ListNode {
    T value;
    ListNode* next;
};

template <typename T>
class ListIterator {
public:
    using difference_type = std::ptrdiff_t;
    using value_type = T;
    using pointer = T*;
    using reference = T&;
    using iterator_category = std::forward_iterator_tag;

    ListIterator() = default;
    explicit ListIterator(ListNode<T>* node) : node_(node) {}

    reference operator*() const { return node_->value; }
    pointer operator->() const { return &node_->value; }

    ListIterator& operator++() {
        node_ = node_->next;
        return *this;
    }

    ListIterator operator++(int) {
        ListIterator old = *this;
        ++*this;
        return old;
    }

    friend bool operator==(const ListIterator& lhs, const ListIterator& rhs) noexcept {
        return lhs.node_ == rhs.node_;
    }

    friend bool operator!=(const ListIterator& lhs, const ListIterator& rhs) noexcept {
        return !(lhs == rhs);
    }

private:
    ListNode<T>* node_ = nullptr;
};

}  // namespace container_internal

// Singly linked list, STL compatible
template <typename T, typename Alloc = std::allocator<T>>
class MyList {
public:
    using value_type = T;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference = T&;
    using const_reference = const T&;
    using iterator = container_internal::ListIterator<T>;

    MyList() = default;
    MyList(const MyList&) = delete;
    MyList& operator=(const MyList&) = delete;

    ~MyList() {
        while (head_ != nullptr) {
            Node* next = head_->next;
            NodeTraits::destroy(alloc_, head_);
            NodeTraits::deallocate(alloc_, head_, 1);
            head_ = next;
        }
    }

    iterator begin() noexcept { return iterator(head_); }
    iterator end() noexcept { return iterator(); }

    [[nodiscard]] bool empty() const noexcept { return size_ == 0; }
    [[nodiscard]] size_type size() const noexcept { return size_; }

    void push_back(const T& value) {
        Node* node = NodeTraits::allocate(alloc_, 1);
        try {
            NodeTraits::construct(alloc_, node, Node{value, nullptr});
        } catch (...) {
            NodeTraits::deallocate(alloc_, node, 1);
            throw;
        }

        if (tail_ == nullptr) {
            head_ = node;
        } else {
            tail_->next = node;
        }
        tail_ = node;
        ++size_;
    }

private:
    using Node = container_internal::ListNode<T>;
    using NodeAlloc = typename std::allocator_traits<Alloc>::template rebind_alloc<Node>;
    using NodeTraits = std::allocator_traits<NodeAlloc>;

    NodeAlloc alloc_;
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    size_type size_ = 0;
};
