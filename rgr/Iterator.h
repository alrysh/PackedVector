#pragma once
#include <iterator>
#include <cstddef>

template <typename T, typename VectorType>
class Iterator {
private:
    VectorType* VecPtr;
    unsigned Index;   

public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type        = T;
    using difference_type   = std::ptrdiff_t;
    using pointer           = typename VectorType::reference*; 
    using reference         = typename VectorType::reference;
  
    Iterator(VectorType* vec = nullptr, unsigned index = 0) 
        : VecPtr(vec), Index(index) {}

    Iterator& operator=(const Iterator& other) {
        if (this != &other) {
            this->VecPtr = other.VecPtr;
            this->Index = other.Index;
        }
        return *this;
    }

    typename VectorType::reference operator*() const {
        return typename VectorType::reference(*VecPtr, Index);
    }

    Iterator& operator++() { 
        ++Index;
        return *this;
    }

    Iterator operator++(int) {
        Iterator temp = *this;
        ++Index;
        return temp;
    }

    Iterator& operator--() { 
        --Index;
        return *this;
    }

    Iterator operator--(int) { 
        Iterator temp = *this;
        --Index;
        return temp;
    }

    bool operator==(const Iterator& other) const {
        return VecPtr == other.VecPtr && Index == other.Index;
    }

    bool operator!=(const Iterator& other) const {
        return !(*this == other);
    }

    bool operator< (const Iterator& other) const { return Index <  other.Index; }
    bool operator> (const Iterator& other) const { return Index >  other.Index; }
    bool operator<=(const Iterator& other) const { return Index <= other.Index; }
    bool operator>=(const Iterator& other) const { return Index >= other.Index; }

    Iterator& operator+=(difference_type n) {
        Index += n;
        return *this;
    }

    Iterator operator+(difference_type n) const {
        Iterator temp = *this;
        return temp += n;
    }

    Iterator& operator-=(difference_type n) {
        Index -= n;
        return *this;
    }

    Iterator operator-(difference_type n) const {
        Iterator temp = *this;
        return temp -= n;
    }

    difference_type operator-(const Iterator& other) const {
        return static_cast<difference_type>(Index) - static_cast<difference_type>(other.Index);
    }

    typename VectorType::reference operator[](difference_type n) const {
        return typename VectorType::reference(*VecPtr, Index + n);
    }

    class PointerProxy {
        typename VectorType::reference ref;
    public:
        PointerProxy(typename VectorType::reference r) : ref(r) {}
        typename VectorType::reference* operator->() { return &ref; }
    };

    PointerProxy operator->() const {
        return PointerProxy(operator*());
    }
};