#ifndef _UNROLLED_LIST_
#define _UNROLLED_LIST_

#include <memory>
#include <compare>
#include <stdexcept>
#include <limits>
#include "iterator_values.h"
#include "node_list.h"
#include "iterator.h"

template<typename T, size_t NodeMaxSize = 10, typename Allocator = std::allocator<T>>
class unrolled_list {
private:
    using iterator_val = iterator_value<T>;
public:
    using value_type = T;
    using reference = value_type&;
    using const_reference = const value_type&;
    using iterator = const_iterator_unrolled_list<iterator_val, NodeMaxSize>;
    using const_iterator = const_iterator_unrolled_list<iterator_val, NodeMaxSize>;
    using difference_type = typename iterator::difference_type;
    using size_type = typename std::make_unsigned<difference_type>::type;
private:
    using Node = NodeUnrolledList<iterator_val, NodeMaxSize>;
public:
    using alloc_type = std::allocator_traits<Allocator>;
    using alloc_node = std::allocator_traits<alloc_type>::template rebind_alloc<Node>;
public:
    //required Container
    unrolled_list() noexcept : start_node_(nullptr), end_node_(nullptr), size_(0) {}

    unrolled_list(unrolled_list&& other) noexcept 
    : start_node_(other.start_node_), end_node_(other.end_node_), size_(other.size_) {
        other.start_node_ = nullptr;
        other.end_node_ = nullptr;
    }

    unrolled_list(unrolled_list& other) {

    }

    unrolled_list& operator=(unrolled_list& other) {}
    unrolled_list& operator=(unrolled_list&& other) {}
    iterator begin() noexcept {}
    iterator end() noexcept {}
    const_iterator cbegin() const noexcept {}
    const_iterator cend() const noexcept {}
    const_iterator begin() const noexcept {}
    const_iterator end() const noexcept {}

    bool operator==(const unrolled_list& other) {
        return std::equal(begin(), end(), other.begin(), other.end());
    }
    
    bool operator!=(const unrolled_list& other) {
        return !(*this == other);
    }
    
    void swap(const unrolled_list& rhs) {}

    size_type size() const noexcept {
        return size_;
    }

    size_type max_size() const noexcept {
        return std::numeric_limits<difference_type>::max();
    }

    bool empty() const noexcept {
        return size_ == 0;
    }

    ~unrolled_list() {
        iterator it = begin();
        while (it != end()) {
            
        }
    }

    //methods for unrolled linked list
    void insert() {

    }

    void erase() noexcept(std::is_nothrow_copy_constructible_v<T>){

    }

    void clear() noexcept {

    }

    void push_back(const_reference value) {
        if (!end_node_) {
            end_node_ = Node::BuyNode(allocator_node_);
            start_node_ = end_node_;
        }

        if (end_node_->IsFull()) {
            Node* new_node = Node::BuyNode(allocator_node_);
            new_node->PushBack(value);
        } else {
            end_node_->PushBack(value);
        }
        ++size_;
    }

    void pop_back() noexcept {
        if (!end_node_) return;

        end_node_->PopBack(allocator_node_);
        
        if (!end_node_->size_) {
            Node* old_end = end_node_;
            if (end_node_->prev_node_) {
                end_node_ = end_node_->prev_node_;
                end_node_->next_node_ = nullptr;
            } else {
                start_node_ = end_node_ = nullptr;
            }
            Node::FreeNode(allocator_, old_end);
        }
        --size_;
    }

    void push_front() {

    }

    void pop_front() noexcept(std::is_nothrow_copy_constructible_v<T>) {

    }
    
private:
    Node* start_node_;
    Node* end_node_;
    size_type size_;
    alloc_type allocator_;
    alloc_node allocator_node_;
};

template<typename T, size_t NodeMaxSize = 10, typename Allocator = std::allocator<T>>
void swap(const unrolled_list<T, NodeMaxSize, Allocator>& lhs, const unrolled_list<T, NodeMaxSize, Allocator>& rhs) {

}

#endif