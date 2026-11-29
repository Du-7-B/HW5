#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP 1

#include <algorithm>
#include <ostream>
#include <cstddef>
#include <stdexcept>

class Dynarray {
public:
  using size_type = std::size_t;
  using value_type = int;
  using pointer = value_type *;
  using reference = value_type &;
  using const_pointer = const value_type *;
  using const_reference = const value_type &;

private:
  size_type len;
  pointer ptr;

public:
  Dynarray() : len(0), ptr(nullptr) {}

  explicit Dynarray(size_type num) : len(num), ptr(new value_type[num]{}) {}

  Dynarray(size_type num, value_type val) : len(num), ptr(new value_type[num]) {
    for (size_type idx = 0; idx < len; ++idx)
      ptr[idx] = val;
  }

  Dynarray(const_pointer beg, const_pointer end)
      : len(beg == end ? 0 : end - beg), ptr(new value_type[len]) {
    for (size_type idx = 0; idx < len; ++idx)
      ptr[idx] = beg[idx];
  }

  Dynarray(const Dynarray &arr) : len(arr.len), ptr(new value_type[len]) {
    for (size_type idx = 0; idx < len; ++idx)
      ptr[idx] = arr.ptr[idx];
  }

  Dynarray(Dynarray &&arr) noexcept : len(arr.len), ptr(arr.ptr) {
    arr.len = 0;
    arr.ptr = nullptr;
  }

  Dynarray &operator=(const Dynarray &arr) {
    if (this != &arr) {
      pointer tmp = new value_type[arr.len];
      for (size_type idx = 0; idx < arr.len; ++idx)
        tmp[idx] = arr.ptr[idx];
      delete[] ptr;
      ptr = tmp;
      len = arr.len;
    }
    return *this;
  }

  Dynarray &operator=(Dynarray &&arr) noexcept {
    if (this != &arr) {
      delete[] ptr;
      ptr = arr.ptr;
      len = arr.len;
      arr.ptr = nullptr;
      arr.len = 0;
    }
    return *this;
  }

  ~Dynarray() {
    delete[] ptr;
  }

  size_type size() const {
    return len;
  }

  bool empty() const {
    return len == 0;
  }

  reference at(size_type idx) {
    if (idx >= len)
      throw std::out_of_range{"Dynarray index out of range!"};
    return ptr[idx];
  }

  const_reference at(size_type idx) const {
    if (idx >= len)
      throw std::out_of_range{"Dynarray index out of range!"};
    return ptr[idx];
  }

  reference operator[](size_type idx) {
    return ptr[idx];
  }

  const_reference operator[](size_type idx) const {
    return ptr[idx];
  }

  bool operator<(const Dynarray &arr) const {
    if (arr.empty())
      return false;
    if (empty())
      return true;
    return std::lexicographical_compare(ptr, ptr + len, arr.ptr, arr.ptr + arr.len);
  }

  bool operator==(const Dynarray &arr) const {
    return len == arr.len && (empty() || std::equal(ptr, ptr + len, arr.ptr));
  }

  bool operator!=(const Dynarray &arr) const {
    return !(*this == arr);
  }

  bool operator>(const Dynarray &arr) const {
    return arr < *this;
  }

  bool operator<=(const Dynarray &arr) const {
    return !(arr < *this);
  }

  bool operator>=(const Dynarray &arr) const {
    return !(*this < arr);
  }

  friend std::ostream &operator<<(std::ostream &out, const Dynarray &arr) {
    out << '[';
    for (size_type idx = 0; idx < arr.len; ++idx) {
      if (idx != 0)
        out << ", ";
      out << arr.ptr[idx];
    }
    return out << ']';
  }
};

#endif
