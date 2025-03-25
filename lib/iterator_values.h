#ifndef _ITERATOR_VALUES_
#define _ITERATOR_VALUES_

template<typename T>
struct iterator_value {
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using iterator_category = std::bidirectional_iterator_tag;
};

#endif