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
    using iterator = IteratorUnrolledList<iterator_val, NodeMaxSize>;
    using const_iterator = ConstIteratorUnrolledList<iterator_val, NodeMaxSize>;
    using difference_type = typename iterator::difference_type;
    using size_type = typename std::make_unsigned<difference_type>::type;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
private:
    using Node = NodeUnrolledList<iterator_val, NodeMaxSize>;
public:
    using allocator_type = Allocator;
    using alloc_node = std::allocator_traits<allocator_type>::template rebind_alloc<Node>;
public:
    //required Container
    unrolled_list() noexcept : size_(0) {
        start_node_.next_node_ = &end_node_;
        end_node_.prev_node_ = &start_node_;
    }

    unrolled_list(const unrolled_list& other)
    : start_node_(Node()), end_node_(Node()) {
        unrolled_list<value_type, NodeMaxSize, allocator_type> temp_list;

        const_iterator it = other.begin();
        Node* temp = &temp_list.start_node_;
        for (; it != other.end(); ++it) {
            if (it.node != temp) {
                Node* new_node = Node::BuyNode(allocator_node_);

                temp->next_node_ = new_node;
                new_node->prev_node_ = temp;
                temp = new_node;
            }

            temp->InitializeValue(allocator_value_, temp->size_, *it);
            ++temp->size_;
        }

        std::swap(*this, temp_list);
        size_ = other.size_;
    }

    unrolled_list& operator=(const unrolled_list& other) {
        if (this == &other) return *this;

        unrolled_list<value_type, NodeMaxSize, allocator_type> temp_list;

        const_iterator it = other.begin();
        Node* temp = &temp_list.start_node_;
        for (; it != other.end(); ++it) {
            if (it.node != temp) {
                Node* new_node = Node::BuyNode(allocator_node_);

                temp->next_node_ = new_node;
                new_node->prev_node_ = temp;
                temp = new_node;
            }

            temp->InitializeValue(allocator_value_, temp->size_, *it);
            ++temp->size_;
        }

        temp_list.allocator_value_ = other.allocator_value_;
        std::swap(*this, temp_list);
        size_ = other.size_;

        return *this;
    }

    iterator begin() noexcept {
        return iterator(start_node_.next_node_, 0);
    }

    iterator end() noexcept {
        return iterator(end_node_.prev_node_->next_node_, 0);
    }

    const_iterator cbegin() const noexcept {
        return const_iterator(start_node_.next_node_, 0);
    }
    
    const_iterator cend() const noexcept {
        return const_iterator(end_node_.prev_node_->next_node_, 0);
    }
    
    const_iterator begin() const noexcept {
        return cbegin();
    }

    const_iterator end() const noexcept {
        return cend();
    }

    bool operator==(const unrolled_list& other) const noexcept {
        return std::equal(begin(), end(), other.begin(), other.end());
    }

    bool operator!=(const unrolled_list& other) const noexcept {
        return !(*this == other);
    }

    void swap(const unrolled_list& rhs) noexcept {
        std::swap(size_, rhs.size_);
        std::swap(allocator_value_, rhs.allocator_value_);
        std::swap(allocator_node_, rhs.allocator_node_);
        std::swap(start_node_, rhs.start_node_);
        std::swap(end_node_, rhs.end_node_);
    }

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
        size_ = 0;
        Node::FreeNonHead(allocator_node_, allocator_value_, start_node_.next_node_);
        start_node_.next_node_ = &end_node_;
        end_node_.prev_node_ = &start_node_;
    }

    //reversible container
    reverse_iterator rbegin() {
        return reverse_iterator(end());
    }

    reverse_iterator rend() {
        return reverse_iterator(begin());
    }

    const_reverse_iterator crbegin() const {
        return const_reverse_iterator(end());
    }

    const_reverse_iterator crend() const {
        return const_reverse_iterator(begin());
    }
    
    const_reverse_iterator rbegin() const {
        return crbegin();
    }

    const_reverse_iterator rend() const {
        return crend();
    }

    //sequnce container
    unrolled_list(size_type count_copy, const_reference value) {
        unrolled_list temp;

        for (size_type i = 0; i < count_copy; ++i) {
            temp.push_back(value);
        }

        std::swap(temp, *this);
    }

    template<typename InputIterator>
    unrolled_list(InputIterator i, InputIterator j) {
        unrolled_list temp;

        for (; i != j; ++i) {
            temp.push_back(*i);
        }

        std::swap(temp, *this);
    }

    unrolled_list(std::initializer_list<value_type> list) {
        unrolled_list temp;

        for (value_type& value : list) {
            temp.push_back(value);
        }

        std::swap(temp, *this);
    }

    unrolled_list& operator=(std::initializer_list<value_type>& list) {
        unrolled_list temp(list);

        std::swap(temp, *this);
        
        return *this;
    }

    iterator insert(const_iterator it, const_reference value) {
        bool is_buy_start = false;
        if (end_node_.prev_node_ == &start_node_) {
            Node* new_node = Node::BuyNode(allocator_node_);
            start_node_.next_node_ = new_node;
            end_node_.prev_node_ = new_node;
            new_node->next_node_ = &end_node_;
            new_node->prev_node_ = &start_node_;
            is_buy_start = true;
        }

        Node* node = it.node;
        size_type index = it.index_of_node;

        if (node == &end_node_) {
            node = end_node_.prev_node_;
            index = node->size_;
        }

        if (node->IsFull()) {
            Node* new_node = Node::BuyNode(allocator_node_);
            Node::MoveDataNode(allocator_value_, node, new_node, NodeMaxSize / 2, node->size_);

            new_node->next_node_ = node->next_node_;
            new_node->prev_node_ = node;
            node->next_node_->prev_node_ = new_node;
            node->next_node_ = new_node;

            if (index > node->size_) {
                index -= node->size_;
                node = new_node;
            }
        }

        try {
            if (index == node->size_) {
                node->PushBack(allocator_value_, value);
            } else {
                node->Insert(allocator_value_, index, value);
            }
        } catch (...) {
            if (is_buy_start) {
                Node* del = end_node_.prev_node_;
                start_node_.next_node_ = &end_node_;
                end_node_.prev_node_ = &start_node_;
                Node::FreeNode(allocator_node_, allocator_value_, del);
            }
            throw;
        }
        ++size_;
        return iterator(node, index);
    }

    iterator insert(const_iterator it, size_type count, const_reference value) {
        if (count == 0) {
            return iterator(it.node, it.index_of_node);
        }

        unrolled_list temp(*this);
        size_type pos = std::distance(begin(), it);

        iterator insert_pos = temp.begin();
        std::advance(insert_pos, pos);
        for (size_type i = 0; i < count; ++i) {
            insert_pos = temp.insert(insert_pos, value);
            ++insert_pos;
        }

        std::swap(*this, temp);

        insert_pos = begin();
        std::advance(insert_pos, pos + 1);
        return insert_pos;
    }
    
    template<typename InputIterator>
    iterator insert(const_iterator it, InputIterator i, InputIterator j) {
        if (i == j) {
            return it;
        }

        unrolled_list temp(*this);
        size_type pos = std::distance(begin(), it);
        iterator pos_in_temp = temp.begin();
        std::advance(pos_in_temp, pos);

        for (auto iter = i; iter != j; ++iter) {
            pos_in_temp = temp.insert(pos_in_temp, *iter);
            ++pos_in_temp;
        }

        std::swap(*this, temp);
        iterator result = begin();
        std::advance(result, pos + 1);
    }
    
    iterator insert(const_iterator it, std::initializer_list<value_type> list) {
        return insert(it, list.begin(), list.end());
    }

    iterator erase(const_iterator it) noexcept(std::is_nothrow_copy_constructible_v<value_type>) {
        if (it.node == &end_node_) return iterator(it.node, it.index_of_node);
    
        Node* node = it.node;
        size_type index = it.index_of_node;
        
        node->Erase(allocator_value_, index);
        
        iterator result;
        if (index < node->size_) {
            result = iterator(node, index);
        } else {
            result = iterator(node->next_node_, 0);
        }
        
        --size_;
    
        if (node->size_ == 0 && node != &start_node_) {
            node->prev_node_->next_node_ = node->next_node_;
            node->next_node_->prev_node_ = node->prev_node_;
            Node::FreeNode(allocator_node_, allocator_value_, node);
        }

        return result;
    }


    iterator erase(const_iterator first, const_iterator last) noexcept(std::is_nothrow_copy_constructible_v<value_type>) {
        while (first != last) {
            first = erase(first);
        }

        return first;
    }

    void clear() noexcept {
        this->~unrolled_list();
    }

    template<typename InputIterator>
    void assign(InputIterator i, InputIterator j) {
        unrolled_list temp(i, j);

        std::swap(temp, *this);
    }

    void assign(std::initializer_list<value_type>& list) {
        return assign(list.begin(), list.end());
    }

    void assign(size_type count, const_reference value) {
        unrolled_list temp;

        for (size_type i = 0; i < count; ++i) {
            temp.push_back(value);
        }

        std::swap(temp, *this);
    }

    reference front() {
        return *begin();
    }

    const_reference front() const {
        return *begin();
    }

    reference back() {
        return *(--end());
    }
    
    const_reference back() const {
        return *(--end());
    }

    void push_back(const_reference value) {
        bool is_buy_start = false;
        if (end_node_.prev_node_ == &start_node_) {
            Node* new_node = Node::BuyNode(allocator_node_);
            start_node_.next_node_ = new_node;
            end_node_.prev_node_ = new_node;
            new_node->next_node_ = &end_node_;
            new_node->prev_node_ = &start_node_;
            is_buy_start = true;
        }

        Node* last_node = end_node_.prev_node_;

        if (last_node->IsFull()) {
            Node* new_node = Node::BuyNode(allocator_node_);
        
            try {
                new_node->PushBack(allocator_value_, value);
            } catch(...) {
                Node::FreeNode(allocator_node_, allocator_value_, new_node);
                throw;
            }
            
            new_node->next_node_ = &end_node_;
            new_node->prev_node_ = last_node;
            end_node_.prev_node_ = new_node;
            last_node->next_node_ = new_node;
        } else {
            try {
                last_node->PushBack(allocator_node_, value);
            } catch (...) {
                if (is_buy_start) {
                    start_node_.next_node_ = &end_node_;
                    end_node_.prev_node_ = &start_node_;
                    Node::FreeNode(allocator_node_, allocator_value_, last_node);
                }
                throw;
            }
        }

        ++size_;
    }

    void pop_back() noexcept {
        if (end_node_.prev_node_ == &start_node_) return;

        Node* last_node = end_node_.prev_node_;
        last_node->PopBack(allocator_value_);

        if (!last_node->size_) {
            end_node_.prev_node_ = last_node->prev_node_;
            last_node->prev_node_->next_node_ = &end_node_;
            Node::FreeNode(allocator_node_, allocator_value_, last_node);
        }
        --size_;
    }

    void push_front(const_reference value) {
        bool is_buy_start = false;
        if (end_node_.prev_node_ == &start_node_) {
            Node* new_node = Node::BuyNode(allocator_node_);
            start_node_.next_node_ = new_node;
            end_node_.prev_node_ = new_node;
            new_node->next_node_ = &end_node_;
            new_node->prev_node_ = &start_node_;
            is_buy_start = true;
        }
        
        Node* first_node = start_node_.next_node_;
        
        if (first_node->IsFull()) {
            Node* new_node = Node::BuyNode(allocator_node_);

            try {
                new_node->PushFront(allocator_value_, value);
            } catch (...) {
                Node::FreeNode(allocator_node_, allocator_value_, new_node);
            }

            new_node->prev_node_ = &start_node_;
            new_node->next_node_ = first_node;
            start_node_.next_node_ = new_node;
            first_node->prev_node_ = new_node;
        } else {
            try {
                first_node->PushFront(allocator_value_, value);
            } catch (...) {
                if (is_buy_start) {
                    start_node_.next_node_ = &end_node_;
                    end_node_.prev_node_ = &start_node_;
                    Node::FreeNode(allocator_node_, allocator_value_, first_node);
                    throw;
                }
            }
        }
        ++size_;
    }

    void pop_front() noexcept(std::is_nothrow_copy_constructible_v<value_type>) {
        if (end_node_.prev_node_ == &start_node_) return;

        Node* first_node = start_node_.next_node_;
        first_node->PopFront(allocator_value_);

        if (!first_node->size_) {
            start_node_.next_node_ = first_node->next_node_;
            first_node->next_node_->prev_node_ = &start_node_;
            Node::FreeNode(allocator_node_, allocator_value_, first_node);
        }
        --size_;
    }

    //requiered AllocatorAware containter
    unrolled_list(allocator_type alloc) : size_(0) {
        allocator_value_ = alloc;
        start_node_.next_node_ = &end_node_;
        end_node_.prev_node_ = &start_node_;
    }

    unrolled_list(const unrolled_list& other, const allocator_type& alloc) 
    : size_(0) {
        unrolled_list temp(other);
        temp.allocator_value_ = alloc;

        std::swap(temp, *this);
    }

    template<typename InputIterator>
    unrolled_list(InputIterator i, InputIterator j, const allocator_type& alloc) {
        unrolled_list temp(i, j);
        temp.allocator_value_ = alloc;

        std::swap(temp, *this);
    }

    allocator_type get_allocator() const {
        return allocator_value_;
    }

private:
    Node start_node_;
    Node end_node_;
    size_type size_;
    allocator_type allocator_value_;
    alloc_node allocator_node_;
};

#endif