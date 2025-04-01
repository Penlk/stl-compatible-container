#ifndef _ITERATOR_UNROLLED_LIST_
#define _ITERATOR_UNROLLED_LIST_

#include "node_list.h"

template<typename iterator_value, size_t NodeMaxSize>
class iterator_unrolled_list {
public:
    using difference_type = typename iterator_value::difference_type;
    using reference = typename iterator_value::reference;
    using pointer = typename iterator_value::pointer;
    using iterator_category = typename iterator_value::iterator_category;
    using size_type = std::make_unsigned<difference_type>::type;
private:
    using Node = NodeUnrolledList<iterator_value, NodeMaxSize>;

public:
    iterator_unrolled_list(Node* node, size_type index) : node(node), index_of_node(index) {}

    std::strong_ordering operator<=>(const iterator_unrolled_list& other) const {
        if (difference_type cmp = node <=> other.node; cmp != 0) return cmp;

        return index_of_node <=> other.index_of_node;
    }

    bool operator==(const iterator_unrolled_list& other) const {
        return other.node == node && other.index_of_node == index_of_node;
    }

    bool operator!=(const iterator_unrolled_list& other) const {
        return !operator==(other);
    }



    ~iterator_unrolled_list() = default;

    iterator_unrolled_list& operator++() {
        if (!node) return *this;

        if (node->size_ > index_of_node + 1) {
            ++index_of_node;
        } else {
            node = node->next_node_;
            index_of_node = 0;
        }

        return *this;
    }

    iterator_unrolled_list operator++(int) {
        iterator_unrolled_list temp = *this;
        ++(*this);
        return temp;
    }

    iterator_unrolled_list& operator--() {
        if (index_of_node > 0) {
            --index_of_node;
        } else {
            node = node->prev_node_;
            index_of_node = node->size_ - 1;
        }

        return *this;
    }

    iterator_unrolled_list operator--(int) {
        iterator_unrolled_list temp = *this;
        --(*this);
        return temp;
    }

    reference operator*() {
        return *(node->store_ + index_of_node);
    }

    pointer operator->() {
        return node->store_ + index_of_node;
    }

    iterator_unrolled_list(const iterator_unrolled_list& other) 
    : node(other.node), 
    index_of_node(other.index_of_node) {}

    iterator_unrolled_list& operator=(const iterator_unrolled_list& other) {
        if (this == &other) return *this;

        node = other.node;
        index_of_node = other.index_of_node;
        return *this;
    }

private:
    Node* node;
    size_type index_of_node;
};

template<typename iterator_value, size_t NodeMaxSize>
class const_iterator_unrolled_list {
public:
    using difference_type = typename iterator_value::difference_type;
    using reference = typename iterator_value::reference;
    using pointer = typename iterator_value::pointer;
    using iterator_category = typename iterator_value::iterator_category;
    using size_type = std::make_unsigned<difference_type>::type;
private:
    using Node = NodeUnrolledList<iterator_value, NodeMaxSize>;

public:
    const_iterator_unrolled_list(Node* node, size_type index) : node(node), index_of_node(index) {}

    std::strong_ordering operator<=>(const const_iterator_unrolled_list& other) const {
        if (difference_type cmp = node <=> other.node; cmp != 0) return cmp;

        return index_of_node <=> other.index_of_node;
    }

    bool operator==(const const_iterator_unrolled_list& other) const {
        return other.node == node && other.index_of_node == index_of_node;
    }

    bool operator!=(const const_iterator_unrolled_list& other) const {
        return !operator==(other);
    }

    ~const_iterator_unrolled_list() = default;

    const_iterator_unrolled_list& operator++() {
        if (!node) return *this;

        if (node->size_ > index_of_node + 1) {
            ++index_of_node;
        } else {
            node = node->next_node_;
            index_of_node = 0;
        }

        return *this;
    }

    const_iterator_unrolled_list operator++(int) {
        const_iterator_unrolled_list temp = *this;
        ++(*this);
        return temp;
    }

    const_iterator_unrolled_list& operator--() {
        if (index_of_node > 0) {
            --index_of_node;
        } else {
            node = node->prev_node_;
            index_of_node = node->size_ - 1;
        }

        return *this;
    }

    const_iterator_unrolled_list operator--(int) {
        const_iterator_unrolled_list temp = *this;
        --(*this);
        return temp;
    }

    const reference operator*() {
        return *(node->store_ + index_of_node);
    }

    pointer operator->() {
        return node->store_ + index_of_node;
    }

    const_iterator_unrolled_list(const const_iterator_unrolled_list& other) 
    : node(other.node), 
    index_of_node(other.index_of_node) {}
    
    const_iterator_unrolled_list(const iterator_unrolled_list<iterator_value, NodeMaxSize>& other) 
    : node(other.node), 
    index_of_node(other.index_of_node) {}

    const_iterator_unrolled_list& operator=(const const_iterator_unrolled_list& other) {
        if (this == &other) return *this;

        node = other.node;
        index_of_node = other.index_of_node;
        return *this;
    }

private:
    Node* node;
    size_type index_of_node;
};

#endif