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
    NodeUnrolledList() : size_(0) {}

    template<typename AllocatorValue>
    NodeUnrolledList(AllocatorValue& allocator, NodeUnrolledList& lhs, NodeUnrolledList& rhs)
    : size_(0) {
        if (lhs.size_ + rhs.size_ > NodeMaxSize) {
            throw std::invalid_argument("Too much");
        }

        for (size_t i = 0; i < lhs.size_; ++i) {
            PushBack(allocator, *(lhs.GetPointer() + i));
        }

        for (size_t i = 0; i < rhs.size_; ++i) {
            PushBack(allocator, *(rhs.GetPointer() + i));
        }
    }

    NodeUnrolledList(const NodeUnrolledList&) = default;

    NodeUnrolledList& operator=(const NodeUnrolledList&) = default;

    std::strong_ordering operator<=>(const NodeUnrolledList& other) const = default;

    bool IsFull() noexcept {
        return size_ >= NodeMaxSize;
    }

    value_type* GetPointer() {return reinterpret_cast<value_type*>(store_);}

    template<typename AllocatorValue>
    void CopyElements(AllocatorValue& allocator, NodeUnrolledList& other, size_t start_index, size_t end_index) {
        for (size_t i = start_index; i < other.size_ && i < end_index; ++i) {
            PushBack(allocator, *(other.GetPointer() + i));
        }
    }

    template<typename AllocatorValue>
    static void ShiftLeft(AllocatorValue& allocator, NodeUnrolledList* node, size_type shift) 
    noexcept(std::is_nothrow_copy_constructible_v<value_type>) {
        size_type start_index = shift;

        for (size_type i = start_index; i < node->size_; ++i) {
            node->InitializeValue(allocator, i - shift, *(node->GetPointer() + i));
            node->DestructValue(allocator, i);
        }
    }

    template<typename AllocatorValue>
    static void ShiftRight(AllocatorValue& allocator, NodeUnrolledList* node, size_type shift) {
        difference_type start_index = node->size_ - 1;
        
        for (difference_type i = start_index; i >= 0; --i) {
            node->InitializeValue(allocator, i + shift, *(node->GetPointer() + i));
            node->DestructValue(allocator, i);
        }
    }

    template<typename AllocatorValue>
    void InitializeValue(AllocatorValue& allocator, size_type index, const value_type& value) {

        std::allocator_traits<AllocatorValue>::construct(allocator, GetPointer() + index, value);
    }

    template<typename AllocatorValue>
    void DestructValue(AllocatorValue& allocator, size_type index) noexcept {
        if (index > size_ - 1) return;

        std::allocator_traits<AllocatorValue>::destroy(allocator, GetPointer() + index);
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

        if constexpr (std::is_nothrow_copy_constructible_v<value_type>) {
            ShiftRight(allocator, this, 1);
            InitializeValue(allocator, 0, value);
            ++size_;
        } else {
            NodeUnrolledList temp_value;
            temp_value.PushBack(allocator, value);
            NodeUnrolledList temp(allocator, temp_value, *this);
            std::swap(temp, *this);
            DestructData(allocator, &temp);
        }
    }

    template<typename AllocatorValue>
    void Insert(AllocatorValue& allocator, size_type index, const value_type& value) {
        if constexpr (noexcept(std::is_nothrow_copy_constructible_v<value_type>)) {
            for (difference_type i = size_ - 1; i >= static_cast<difference_type>(index); --i) {
                InitializeValue(allocator, i + 1, *(GetPointer() + i));
                DestructValue(allocator, i);
            }
            InitializeValue(allocator, index, value);
            ++size_;
        } else {
            NodeUnrolledList temp;
            temp.CopyElements(allocator, *this, 0, index);
            temp.PushBack(allocator, value);
            temp.CopyElements(allocator, *this, index, size_);
            std::swap(temp, *this);
            DestructData(allocator, &temp);
        }

    }

    template<typename AllocatorValue>
    void Erase(AllocatorValue& allocator, size_type index) 
    noexcept(std::is_nothrow_copy_constructible_v<value_type>) {
        if constexpr (std::is_nothrow_copy_constructible_v<value_type>) {
            for (size_type i = index + 1; i < size_; ++i) {
                InitializeValue(allocator, i - 1, *(GetPointer() + i));
                DestructValue(allocator, i);
            }
            --size_;
        } else {
            NodeUnrolledList temp;
            temp.CopyElements(allocator, *this, 0, index);
            temp.CopyElements(allocator, index + 1, size_);
            std::swap(temp, *this);
            DestructData(allocator, &temp);
        }
    }


    template<typename AllocatorValue>
    void PopBack(AllocatorValue& allocator) noexcept {
        if (!size_) return;

        DestructValue(allocator, size_ - 1);
        --size_;
    }
    
    template<typename AllocatorValue>
    void PopFront(AllocatorValue& allocator) 
    noexcept(std::is_nothrow_copy_constructible_v<value_type>) {
        if (!size_) return;

        if constexpr (std::is_nothrow_copy_constructible_v<value_type>) {
            DestructValue(allocator, 0);
            ShiftLeft(allocator, this, 1);
            --size_;
        } else {
            NodeUnrolledList temp;
            temp.CopyElements(allocator, *this, 1, size_);
            std::swap(temp, *this);
            DestructData(allocator, &temp);
        }
    }
    
    template<typename AllocatorValue>
    static void MoveDataNode(AllocatorValue& allocator, NodeUnrolledList* source, 
        NodeUnrolledList* target_empty, size_type start, size_type end) {
        if (target_empty->size_) {
            throw std::invalid_argument("Not empty target"); 
        }

        target_empty->CopyElements(allocator, *source, start, end);

        size_type actual_end = (source->size_ < end ? source->size_ : end);
        size_type count = actual_end > start ? actual_end - start : 0;

        for (size_type i = 0; i < count; ++i) {
            source->PopBack(allocator);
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

    template<typename AllocatorValue>
    static void DestructData(AllocatorValue& allocator_value, NodeUnrolledList* node) noexcept {
        for (size_type i = 0; i < node->size_; ++i) {
            node->DestructValue(allocator_value, i);
        }
    }

    template<typename AllocatorNode, typename AllocatorValue>
    static void FreeNode(AllocatorNode& allocator_node,
                         AllocatorValue& allocator_value, 
                         NodeUnrolledList* node) noexcept {

        DestructData(allocator_value, node);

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

    ~NodeUnrolledList() = default;

    NodeUnrolledList* next_node_ = nullptr;
    NodeUnrolledList* prev_node_ = nullptr;
    alignas(alignof(value_type)) char store_[bytes];
    size_type size_;
};

#endif