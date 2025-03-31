#ifndef _NODE_UNROLLED_LIST_
#define _NODE_UNROLLED_LIST_

#include <memory>
#include <stdexcept>
#include <compare>

template<typename iterator_value, size_t NodeMaxSize = 10>
struct NodeUnrolledList {
public:
    using value_type = typename iterator_value::value_type;
    using difference_type = typename iterator_value::difference_type;
    using size_type = typename std::make_unsigned<difference_type>::type;

private:
    inline static constexpr size_t bytes = sizeof(value_type) * NodeMaxSize;

public:
    NodeUnrolledList() : size_(0) {
        store_ = static_cast<value_type*>(::operator new(bytes));
    }

    NodeUnrolledList(bool faked_node) : size_(0) {}

    std::strong_ordering operator<=>(const NodeUnrolledList& other) const = default;

    bool IsFull() noexcept {
        return size_ >= NodeMaxSize;
    }

    template<typename AllocatorValue>
    static void ShiftLeft(AllocatorValue& allocator, NodeUnrolledList* node, size_type shift) 
    noexcept(std::is_nothrow_copy_constructible_v<value_type>)  {
        size_type start_index = (NodeMaxSize - shift) % NodeMaxSize;

        for (size_type i = start_index; i < node->size_; ++i) {
            node->InitializeValue(allocator, i - shift, *(node->store_ + i));
            node->DestructValue(allocator, i);
        }
    }

    template<typename AllocatorValue>
    static void ShiftRight(AllocatorValue& allocator, NodeUnrolledList* node, size_type shift) {
        difference_type start_index = node->size_ - 1;
        
        for (difference_type i = start_index; i >= 0; --i) {
            node->InitializeValue(allocator, i + shift, *(node->store_ + i));
            node->DestructValue(allocator, i);
        }
    }

    template<typename AllocatorValue>
    void InitializeValue(AllocatorValue& allocator, size_type index, const value_type& value) {
        // if (index + 1 <= size_) {
        //     throw std::invalid_argument("Already is intiliazed");
        // }

        std::allocator_traits<AllocatorValue>::construct(allocator, store_ + index, value);
    }

    template<typename AllocatorValue>
    void DestructValue(AllocatorValue& allocator, size_type index) noexcept {
        if (index > size_ - 1) return;

        std::allocator_traits<AllocatorValue>::destroy(allocator, store_ + index);
    }

    template<typename AllocatorValue>
    void PushBack(AllocatorValue& allocator, const value_type& value) {
        if (IsFull()) {
            throw std::invalid_argument("Node is full");
        }

        InitializeValue(allocator, size_, value);
        ++size_;
    }

    template<typename AllocatorValue>
    void PushFront(AllocatorValue& allocator, const value_type& value) {
        if (IsFull()) {
            throw std::invalid_argument("Node is full");
        }

        if constexpr (noexcept(std::is_nothrow_copy_constructible_v<value_type>)) {
            ShiftRight(allocator, this, 1);
            InitializeValue(allocator, 0, value);
        } else {
            value_type* temp_store = static_cast<value_type*>(::operator new(bytes));
            size_type initialized_count = 0;
            try {
                std::allocator_traits<AllocatorValue>::construct(allocator, temp_store, value);
                ++initialized_count;
                for (size_type i = 0; i < size_; ++i) {
                    std::allocator_traits<AllocatorValue>::construct(allocator, temp_store + (i + 1), 
                    *(store_ + i));
                    ++initialized_count;
                }
            } catch (...) {
                for (size_type i = 0; i < initialized_count; ++i) {
                    std::allocator_traits<AllocatorValue>::destroy(allocator, temp_store + i);
                }

                ::operator delete(temp_store);
                throw;
            }

            for (size_type i = 0; i < initialized_count; ++i) {
                std::allocator_traits<AllocatorValue>::destroy(allocator, store_ + i);
            }
            
            ::operator delete(store_);
            store_ = temp_store;
        }
        
        ++size_;
    }

    template<typename AllocatorValue>
    void Insert(AllocatorValue& allocator, size_type index, value_type& value) {
        if constexpr (noexcept(std::is_nothrow_copy_constructible_v<value_type>)) {
            for (difference_type i = size_ - 1; i >= index; --i) {
                InitializeValue(allocator, i + 1, *(store_ + i));
                DestructValue(allocator, i);
            }
            InitializeValue(allocator, index, value);
        } else {
            value_type* temp_store = static_cast<value_type*>(::operator new(bytes));
            size_type initialized_count = 0;
            try {
                for (size_type i = 0; i < index; ++i) {
                    std::allocator_traits<AllocatorValue>::construct(allocator, temp_store + i, *(store_ + i));
                    ++initialized_count;
                }
                std::allocator_traits<AllocatorValue>::construct(allocator, temp_store + index, value);
                ++initialized_count;
                for (size_type i = index; i < size_; ++i) {
                    std::allocator_traits<AllocatorValue>::construct(allocator, temp_store + i + 1, *(store_ + i));
                    ++initialized_count;
                }
            } catch (...) {
                for (size_type i = 0; i < initialized_count; ++i) {
                    std::allocator_traits<AllocatorValue>::destroy(allocator, temp_store + i);
                }
                ::operator delete(temp_store);
                throw;
            }

            for (size_type i = 0; i < size_; ++i) {
                std::allocator_traits<AllocatorValue>::destroy(allocator, store_ + i);
            }
            ::operator delete(store_);
            store_ = temp_store;
        }

        ++size_;
    }

    template<typename AllocatorValue>
    void Erase(AllocatorValue& allocator, size_type index) 
    noexcept(std::is_nothrow_copy_constructible_v<value_type>) {
        if constexpr (noexcept(std::is_nothrow_copy_constructible_v<value_type>)) {
            for (size_type i = index + 1; i < size_; ++i) {
                InitializeValue(allocator, i - 1, *(store_ + i));
                DestructValue(allocator, i);
            }
        } else {
            value_type* temp_store = static_cast<value_type*>(::operator new(bytes));
            size_type initialized_count = 0;
            try {
                for (size_type i = 0; i < index; ++i) {
                    std::allocator_traits<AllocatorValue>::construct(allocator, temp_store + i, *(store_ + i));
                    ++initialized_count;
                }
                for (size_type i = index + 1; i < size_; ++i) {
                    std::allocator_traits<AllocatorValue>::construct(allocator, temp_store + i - 1, *(store_ + i));
                    ++initialized_count;
                }
            } catch (...) {
                for (size_type i = 0; i < initialized_count; ++i) {
                    std::allocator_traits<AllocatorValue>::destroy(allocator, temp_store + i);
                }
                ::operator delete(temp_store);
                throw;
            }

            for (size_type i = 0; i < size_; ++i) {
                std::allocator_traits<AllocatorValue>::destroy(allocator, store_ + i);
            }
            ::operator delete(store_);
            store_ = temp_store;
        }
        
        --size_;
    }


    template<typename AllocatorValue>
    void PopBack(AllocatorValue& allocator) noexcept {
        if (!size_) return;

        DestructValue(allocator, size_);
        --size_;
    }
    
    template<typename AllocatorValue>
    void PopFront(AllocatorValue& allocator) 
    noexcept(std::is_nothrow_copy_constructible_v<value_type>) {
        if (!size_) return;

        if constexpr (std::is_nothrow_copy_constructible_v<value_type>) {

            DestructValue(allocator, size_);
            ShiftLeft(allocator, this, 1);
        } else {
            value_type* temp_store = static_cast<value_type*>(::operator new(bytes));
            size_type initialized_count = 0;
            try {
                for (size_type i = 0; i < size_; ++i) {
                    std::allocator_traits<AllocatorValue>::construct(allocator, temp_store + i, 
                    *(store_ + i + 1));
                    ++initialized_count;
                }
            } catch (...) {
                for (size_type i = 0; i < initialized_count; ++i) {
                    std::allocator_traits<AllocatorValue>::destroy(allocator, temp_store + i);
                }

                ::operator delete(temp_store);
                throw;
            }
            
            for (size_type i = 0; i < initialized_count; ++i) {
                std::allocator_traits<AllocatorValue>::destroy(allocator, store_ + i);
            }

            ::operator delete(store_);
            store_ = temp_store;
        }
        --size_;
    }
    
    template<typename AllocatorValue>
    static void MoveDataNode(AllocatorValue& allocator, NodeUnrolledList& source, 
        NodeUnrolledList& target_empty, size_type start, size_type end) {
        if (target_empty.size_) {
            throw std::invalid_argument("Not empty target"); 
        }

        if constexpr (noexcept(std::is_nothrow_copy_constructible_v<value_type>)) {
            for (size_type i = start; i < source.size_ && i < end; ++i) {
                target_empty.PushBack(allocator, *(source.store_ + i));
            }
        } else {
            value_type* temp_store = static_cast<value_type*>(::operator new(bytes));
            size_type initialized_count = 0;
            try {
                for (size_type i = start; i < source.size_ && i < end; ++i) {
                    std::allocator_traits<AllocatorValue>::construct(allocator, 
                        temp_store + i - start, *(source.store_ + i));
                }
            } catch (...) {
                for (size_type i = 0; i < initialized_count; ++i) {
                    std::allocator_traits<AllocatorValue>::destroy(allocator, temp_store + i);
                }

                ::operator delete(temp_store);
                throw;
            }
            target_empty.store_ = temp_store;
        }

        for (size_type i = start; i < source.size_ && i < end; ++i) {
            source.PopBack(allocator);
        }
    }
    
    template<typename AllocatorNode>
    static NodeUnrolledList* BuyNode(AllocatorNode& allocator) {
        using alloc = std::allocator_traits<AllocatorNode>;
    
        NodeUnrolledList* result = alloc::allocate(allocator, 1);
        try {
            alloc::construct(allocator, result);
        } catch (...) {
            alloc::deallocate(allocator, result, 1);
            throw;
        }

        return result;
    }

    template<typename AllocatorNode, typename AllocatorValue>
    static void FreeNode(AllocatorNode& allocator_node,
                         AllocatorValue& allocator_value, 
                         NodeUnrolledList* node) noexcept {

        for (size_type i = 0; i < node->size_; ++i) {
            node->DestructValue(allocator_value, i);
        }

        ::operator delete(node->store_);

        std::allocator_traits<AllocatorNode>::destroy(allocator_node, node);
        std::allocator_traits<AllocatorNode>::deallocate(allocator_node, node, 1);
    }
    
    template<typename AllocatorNode, typename AllocatorValue>
    static void FreeNonHead(AllocatorNode& allocator_node,
                         AllocatorValue& allocator_value, 
                         NodeUnrolledList* node) noexcept {
        
        NodeUnrolledList* it_node = node;
        while (it_node->next_node_) {
            it_node = it_node->next_node_;
            FreeNode(allocator_node, allocator_value, it_node->prev_node_);
        }
    }

    NodeUnrolledList* next_node_ = nullptr;
    NodeUnrolledList* prev_node_ = nullptr;
    value_type* store_;
    size_type size_;
};

#endif