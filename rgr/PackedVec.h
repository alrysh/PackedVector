#include "Iterator.h"
#include <iostream>
#include <climits>
#include <cstdint>

#define BITWORD_SIZE 64 


template<typename T, unsigned SizeElem>
class PackedVector {
  using BitWord = uint64_t; 
  BitWord* Words;
  unsigned Size;
  BitWord MaskElem;
  unsigned Capacity;

public:
  using size_type = unsigned;
  using iterator = Iterator<T, PackedVector>;

  iterator begin() { return iterator(this, 0); }
  iterator end()   { return iterator(this, Size); }

  BitWord newMask(unsigned size) {
    BitWord mask = 0;
    for (size_t i = 0; i < size; i++) {
      mask = (mask << 1) | 1;
    } 
    return mask;
  }
  BitWord getMask() const { 
    return MaskElem; 
  }

  PackedVector() : Words(nullptr), Size(0), Capacity(0), MaskElem(0) {}

  PackedVector(unsigned size) 
        : Size(size), Capacity(size) {

    MaskElem = newMask(SizeElem);
    unsigned totalBits = size * SizeElem;
    unsigned numWords = (totalBits / BITWORD_SIZE) + 2;
    
    Words = new BitWord[numWords]{0};
  }

  class reference {
 
    BitWord* WordRef;
    unsigned PosInWord;
    PackedVector &Vec;
    unsigned Index;
 
    public:

    reference(PackedVector &vec, unsigned index) 
    : Vec(vec), Index(index) { 
        unsigned globalPos = index * SizeElem;
        WordRef = &vec.Words[globalPos / BITWORD_SIZE];
        PosInWord = globalPos % BITWORD_SIZE;
    }
 
    reference() = delete;
    reference(const reference&) = default;
 
    reference &operator=(const reference& ref) {
      return *this = static_cast<T>(ref);
    }
 
    reference& operator=(T value) {
      BitWord bitValue = static_cast<BitWord>(value); 
      unsigned left = BITWORD_SIZE - PosInWord; //остаток, нужен для first part of elem

      BitWord mask = Vec.getMask();
      if (bitValue > mask) {
        throw std::out_of_range("Errorr: Index > Size");
        //return;
      }

      if (left >= SizeElem) 
      //1) one elem in one word
      {
        BitWord clearMask = mask << PosInWord;
        // mask(11{00}11) & word(10{10}10) = 10{00}10 
        *WordRef = ~clearMask & *WordRef;
        // value | word
        bitValue = bitValue << PosInWord;
        *WordRef = bitValue | *WordRef;
      
      } else {
      //2) one elem in two words
        unsigned ferPartSize = left;
        //unsigned secPartSize = Vec.SizeElem - left;
        // clear last bits
        BitWord clearMaskFer = mask << PosInWord; 
        *WordRef &= ~clearMaskFer;

        // value = 01111; 01111 >> 2; sec_value = 011;
        //ferPartValue - значит, из первого слова
        BitWord ferPartValue = bitValue << PosInWord; 
        BitWord secPartValue = bitValue >> ferPartSize;

        //value | word
        BitWord& nextWord = WordRef[1];
        BitWord clearMaskSec = mask >> ferPartSize; 
        *WordRef |= ferPartValue;
        nextWord &= ~clearMaskSec;
        nextWord = secPartValue | nextWord;
      }
      return *this;
    }

    operator T() const { 
      unsigned left = BITWORD_SIZE - PosInWord;
      BitWord mask = Vec.getMask();
      BitWord elem = 0;

      if (left >= SizeElem) {
        //1) one elem in one word
        elem = (*WordRef >> PosInWord) & mask;
      } 
      else {
      //2) one elem in two words
        unsigned ferPartSize = left;
        
        BitWord ferPartValue = *WordRef >> PosInWord; 
        //BitWord& WordRefNext = Words[WordInd + 1];
        BitWord secPartValue = WordRef[1] << ferPartSize;

        elem = (ferPartValue | secPartValue) & mask;
      }
      return static_cast<T>(elem);
    }

    friend void swap(reference a, reference b) noexcept {
        T temp = static_cast<T>(a);
        a = static_cast<T>(b);
        b = temp;
    }
 
  };

  /* 5 Methods */

  BitWord* copyWords(const PackedVector& another) {
    if (another.Words == nullptr) return nullptr;
    unsigned numWords = (another.Capacity * SizeElem / BITWORD_SIZE) + 2; //another.Capacity
    BitWord* new_Words = new BitWord[numWords];
    for (size_t i = 0; i < numWords; ++i) {
      new_Words[i] = another.Words[i];
    }
    return new_Words;
  }

  PackedVector(const PackedVector& another) 
        : Words(another.Words), Size(another.Size), 
        Capacity(another.Capacity), MaskElem(another.MaskElem) {
    Words = copyWords(another);
  }

  PackedVector& operator=(const PackedVector& another) {
    if (this != &another) {
      delete[] Words;

      Size = another.Size;
      Capacity = another.Capacity;
      MaskElem = another.MaskElem;

      Words = copyWords(another);
    }
    return *this;
  }

  PackedVector(PackedVector&& another) noexcept 
      : Words(another.Words), Size(another.Size), 
        Capacity(another.Capacity), MaskElem(another.MaskElem) {
    another.Words = nullptr;
    another.Size = 0;
    another.Capacity = 0;
  }

  PackedVector& operator=(PackedVector&& another) noexcept {
    if (this != &another) {
      delete[] Words;

      Words = another.Words;
      Size = another.Size;
      Capacity = another.Capacity;
      MaskElem = another.MaskElem;

      another.Words = nullptr;
      another.Size = 0;
      another.Capacity = 0;
    }
    return *this;
  }

  ~PackedVector() {
    delete[] Words;
    Words = nullptr;
    Size = 0;
    Capacity = 0;
  }

  reference operator[](size_t index) {
    // size_t pos = index*SizeElem;
    // reference ref1(*this, pos, SizeElem); 
    // size_t mod = BITWORD_SIZE % pos;

    return reference(*this, index);
  }

  reference at(size_t index) {
    if (index >= Size)
      throw std::out_of_range("Errorr: Index > Size");
    return reference(*this, index);
  }

  void resize(size_t n_size) {

    if (Size < n_size) {
      // + new elems
      if (Capacity < n_size) {
        reserve(n_size);
      } else {
        for (size_t i = Size; i < n_size; ++i) {
        (*this)[i] = 0;
      }
      }
      // for (size_t i = Size; i < n_size; i++) {
      //   push_back(0);
      // }
      Size = n_size;
    } else {
      // for (size_t i = n_size; i < Size; i++) {
      //   erase(i);
      // }
      Size = n_size;
    }
  }

  PackedVector& reserve(size_t n_cap) {
    PackedVector temp(n_cap);
    if (Capacity < n_cap) {
      
      if (Words != nullptr) {
        BitWord* oldData = copyWords(*this); 
        delete[] temp.Words;
        temp.Words = oldData; 
      }
    } 
    //else {
      //nothing to do
      //shrink_to_fit() ?
    temp.Size = this->Size; //из-за конструктора
    *this = std::move(temp);
    return *this;
  }

  PackedVector& push_back(T value) {
    if (Size >= Capacity) {
      size_t n_cap = 0;
      if (Capacity == 0)
        n_cap = 1;
      else
        n_cap = Capacity * 2;
      reserve(n_cap);
    }

    (*this)[Size] = value;
    Size++;

    return *this;
  }

  void erase(unsigned index) {
    if (index >= Size) return;
    for (size_t i = index; i < Size - 1; ++i) {
        (*this)[i] = static_cast<T>((*this)[i + 1]);
    }
    Size--;
  }

  size_t size() {
    return Size;
  }

  bool empty() {
    if (Size == 0) 
        return 1;
    return 0;
  }
  size_t capacity() {
    return Capacity;
  }

  void shrink_to_fit() {
  if (Capacity > Size) {
    reserve(Size); 
    }
  }

  void insert(unsigned index, T value) {
    if (index > Size) return;

    if (Size >= Capacity) {
        reserve(Capacity == 0 ? 1 : Capacity * 2);
    }

    for (size_t i = Size; i > index; --i) {
        (*this)[i] = static_cast<T>((*this)[i - 1]);
    }

    (*this)[index] = value;
    Size++;
    }
};