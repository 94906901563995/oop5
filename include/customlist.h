#pragma once

#include <memory_resource>
#include <iterator>

template <typename T>
class CustomList {
public:
    using allocator_type = std::pmr::polymorphic_allocator<T>;

private:
    struct Node {
        T value;
        Node* prev = nullptr;
        Node* next = nullptr;
    };
    using node_allocator = std::pmr::polymorphic_allocator<Node>;
    Node* head = nullptr;
    Node* tail = nullptr;
    node_allocator alloc;

public:
    class iterator {
        Node* ptr = nullptr;
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        iterator() = default;
        iterator(Node* p) : ptr(p) {}

        reference operator*() {
            return ptr->value;
        }
        pointer operator->() {
            return &(ptr->value);
        }

        iterator& operator++() {
            if (ptr) ptr = ptr->next;
            return *this;
        }
        iterator operator++(int) {
            iterator tmp(*this);
            ++(*this);
            return tmp;
        }

        bool operator==(const iterator& other) const {
            return ptr == other.ptr;
        }
        bool operator!=(const iterator& other) const {
            return ptr != other.ptr;
        }
    };

public:

    CustomList(std::pmr::memory_resource* mem = std::pmr::get_default_resource())
        : alloc(mem) {}
    ~CustomList() {
        clear();
    }

    void push_back(const T& value) {
        Node* node = alloc.allocate(1);
        alloc.construct(node, Node{value});
        if (!head) {
            head = tail = node;
            return;
        }
        tail->next = node;
        node->prev = tail;
        tail = node;
    }

    void clear() {
        Node* cur = head;
        while (cur) {
            Node* next = cur->next;
            alloc.destroy(cur);
            alloc.deallocate(cur, 1);
            cur = next;
        }
        head = tail = nullptr;
    }

    iterator begin() {
        return iterator(head);
    }
    iterator end() {
        return iterator(nullptr);
    }
};