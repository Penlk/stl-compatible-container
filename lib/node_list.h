#ifndef _NODE_UNROLLED_LIST_
#define _NODE_UNROLLED_LIST_

#include <memory>
#include <stdexcept>
#include <compare>

template<typename iterator_value, size_t NodeMaxSize = 10>
struct NodeUnrolledList {
private:
    using value_type = typename iterator_value::value_type;
    using difference_type = typename iterator_value::difference_type;
    using size_type = std::make_unsigned<difference_type>::type;

private:
    inline static constexpr size_t bytes = sizeof(value_type) * NodeMaxSize;

public:
    NodeUnrolledList() : size_(0), next_node_(nullptr), prev_node_(nullptr) {
        store_ = static_cast<value_type*>(::operator new(bytes));
    }

    std::strong_ordering operator<=>(NodeUnrolledList& other) const = default;

    bool IsFull() noexcept {
        return size_ >= NodeMaxSize;
    }

    template<typename AllocatorValue>
    void InitializeValue(AllocatorValue& allocator, size_type index, const value_type& value) {
        if (index <= size_ - 1) {
            throw std::invalid_argument("Already is intiliazed");
        }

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
    void PopBack(AllocatorValue& allocator) noexcept {
        if (!size_) return;

        DestructValue(allocator, size_);
        --size_;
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

        std::allocator_traits<AllocatorNode>::deallocate(node);
    }
    
    NodeUnrolledList* next_node_;
    NodeUnrolledList* prev_node_;
    value_type* store_;
    size_type size_;
};

#endif