#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP 1

#include <cstddef>
#include <stdexcept>

class Dynarray {
  std::size_t len;
  int *ptr;

public:
  Dynarray() : len(0), ptr(nullptr) {}

  explicit Dynarray(std::size_t num) : len(num), ptr(new int[num]{}) {}

  Dynarray(std::size_t num, int val) : len(num), ptr(new int[num]) {
    for (std::size_t idx = 0; idx < len; ++idx)
      ptr[idx] = val;
  }

  Dynarray(const int *beg, const int *end)
      : len(beg == end ? 0 : end - beg), ptr(new int[len]) {
    for (std::size_t idx = 0; idx < len; ++idx)
      ptr[idx] = beg[idx];
  }

  Dynarray(const Dynarray &arr) : len(arr.len), ptr(new int[len]) {
    for (std::size_t idx = 0; idx < len; ++idx)
      ptr[idx] = arr.ptr[idx];
  }

  Dynarray(Dynarray &&arr) noexcept : len(arr.len), ptr(arr.ptr) {
    arr.len = 0;
    arr.ptr = nullptr;
  }

  Dynarray &operator=(const Dynarray &arr) {
    if (this != &arr) {
      int *tmp = new int[arr.len];
      for (std::size_t idx = 0; idx < arr.len; ++idx)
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

  std::size_t size() const {
    return len;
  }

  bool empty() const {
    return len == 0;
  }

  int &at(std::size_t idx) {
    if (idx >= len)
      throw std::out_of_range{"Dynarray index out of range!"};
    return ptr[idx];
  }

  const int &at(std::size_t idx) const {
    if (idx >= len)
      throw std::out_of_range{"Dynarray index out of range!"};
    return ptr[idx];
  }
};

#endif
