#ifndef _ITERATOR_UNROLLED_LIST_
#define _ITERATOR_UNROLLED_LIST_

#include "node_list.h"
// #include "unrolled_list.h"

template<typename T, size_t NodeMaxSize, typename Allocator>
class unrolled_list;

template<typename iterator_value, size_t NodeMaxSize>
class ConstIteratorUnrolledList;

template<typename iterator_value, size_t NodeMaxSize>
class IteratorUnrolledList {
public:
    using difference_type = typename iterator_value::difference_type;
    using reference = typename iterator_value::reference;
    using pointer = typename iterator_value::pointer;
    using iterator_category = typename iterator_value::iterator_category;
    using size_type = std::make_unsigned<difference_type>::type;
    using value_type = iterator_value::value_type;
private:
    using Node = NodeUnrolledList<iterator_value, NodeMaxSize>;

public:
    IteratorUnrolledList() = default;

    IteratorUnrolledList(Node* node, size_type index) : node(node), index_of_node(index) {}

    std::strong_ordering operator<=>(const IteratorUnrolledList& other) const {
        if (difference_type cmp = node <=> other.node; cmp != 0) return cmp;

        return index_of_node <=> other.index_of_node;
    }

    ~IteratorUnrolledList() = default;

    IteratorUnrolledList& operator++() {
        if (!node) return *this;

        if (node->size_ > index_of_node + 1) {
            ++index_of_node;
        } else {
            node = node->next_node_;
            index_of_node = 0;
        }

        return *this;
    }

    IteratorUnrolledList operator++(int) {
        IteratorUnrolledList temp = *this;
        ++(*this);
        return temp;
    }

    IteratorUnrolledList& operator--() {
        if (index_of_node > 0) {
            --index_of_node;
        } else {
            node = node->prev_node_;
            index_of_node = node->size_ - 1;
        }

        return *this;
    }

    IteratorUnrolledList operator--(int) {
        IteratorUnrolledList temp = *this;
        --(*this);
        return temp;
    }

    reference operator*() {
        return *(node->GetPointer() + index_of_node);
    }

    pointer operator->() {
        return node->GetPointer() + index_of_node;
    }

    IteratorUnrolledList(const IteratorUnrolledList& other) 
    : node(other.node), 
    index_of_node(other.index_of_node) {}

    IteratorUnrolledList& operator=(const IteratorUnrolledList& other) {
        if (this == &other) return *this;

        node = other.node;
        index_of_node = other.index_of_node;
        return *this;
    }

    template<typename T, size_t Size, typename Allocator>
    friend class unrolled_list;

    friend class ConstIteratorUnrolledList<iterator_value, NodeMaxSize>;
private:
    Node* node;
    size_type index_of_node;
};

template<typename iterator_value, size_t NodeMaxSize>
class ConstIteratorUnrolledList {
public:
    using difference_type = typename iterator_value::difference_type;
    using reference = typename iterator_value::reference;
    using pointer = typename iterator_value::pointer;
    using iterator_category = typename iterator_value::iterator_category;
    using size_type = std::make_unsigned<difference_type>::type;
    using value_type = iterator_value::value_type;
private:
    using Node = NodeUnrolledList<iterator_value, NodeMaxSize>;

public:
    ConstIteratorUnrolledList(Node* node, size_type index) : node(node), index_of_node(index) {}

    std::strong_ordering operator<=>(const ConstIteratorUnrolledList& other) const {
        if (difference_type cmp = node <=> other.node; cmp != 0) return cmp;

        return index_of_node <=> other.index_of_node;
    }

    ~ConstIteratorUnrolledList() = default;

    ConstIteratorUnrolledList& operator++() {
        if (!node) return *this;

        if (node->size_ > index_of_node + 1) {
            ++index_of_node;
        } else {
            node = node->next_node_;
            index_of_node = 0;
        }

        return *this;
    }

    ConstIteratorUnrolledList operator++(int) {
        ConstIteratorUnrolledList temp = *this;
        ++(*this);
        return temp;
    }

    ConstIteratorUnrolledList& operator--() {
        if (index_of_node > 0) {
            --index_of_node;
        } else {
            node = node->prev_node_;
            index_of_node = node->size_ - 1;
        }

        return *this;
    }

    ConstIteratorUnrolledList operator--(int) {
        ConstIteratorUnrolledList temp = *this;
        --(*this);
        return temp;
    }

    const reference operator*() {
        return *(node->GetPointer() + index_of_node);
    }

    pointer operator->() {
        return node->GetPointer() + index_of_node;
    }

    ConstIteratorUnrolledList(const ConstIteratorUnrolledList& other) 
    : node(other.node), 
    index_of_node(other.index_of_node) {}
    
    ConstIteratorUnrolledList(const IteratorUnrolledList<iterator_value, NodeMaxSize>& other) 
    : node(other.node), 
    index_of_node(other.index_of_node) {}

    ConstIteratorUnrolledList& operator=(const ConstIteratorUnrolledList& other) {
        if (this == &other) return *this;

        node = other.node;
        index_of_node = other.index_of_node;
        return *this;
    }

    // template<typename iterator_value, size_t NodeMaxSize>
    friend bool operator==(ConstIteratorUnrolledList<iterator_value, NodeMaxSize> lhs, 
        ConstIteratorUnrolledList<iterator_value, NodeMaxSize> rhs) {
        return lhs.node == rhs.node && lhs.index_of_node == rhs.index_of_node;
    }

    // template<typename iterator_value, size_t NodeMaxSize>
    friend bool operator!=(ConstIteratorUnrolledList<iterator_value, NodeMaxSize> lhs, 
        ConstIteratorUnrolledList<iterator_value, NodeMaxSize> rhs) {
        return !(lhs == rhs);
    }
    
    template<typename T, size_t Size, typename Allocator>
    friend class unrolled_list;
private:
    Node* node;
    size_type index_of_node;
};

// template<typename iterator_value, size_t NodeMaxSize>
// bool operator==(const_iterator_unrolled_list<iterator_value, NodeMaxSize> lhs, 
//                const_iterator_unrolled_list<iterator_value, NodeMaxSize> rhs) {
//     return lhs.node == rhs.node && lhs.index_of_node == rhs.index_of_node;
// }

// template<typename iterator_value, size_t NodeMaxSize>
// bool operator!=(const_iterator_unrolled_list<iterator_value, NodeMaxSize> lhs, 
//                const_iterator_unrolled_list<iterator_value, NodeMaxSize> rhs) {
//     return !(lhs == rhs);
// }

#endif