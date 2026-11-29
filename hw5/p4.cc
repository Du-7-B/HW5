#ifndef SMART_POINTERS_HPP
#define SMART_POINTERS_HPP 1

#include <cstddef>
#include <utility>

template <typename T>
class UniquePtr {
  T *ptr;

public:
  UniquePtr() : ptr(nullptr) {}

  explicit UniquePtr(T *raw) : ptr(raw) {}

  UniquePtr(const UniquePtr &) = delete;
  UniquePtr &operator=(const UniquePtr &) = delete;

  UniquePtr(UniquePtr &&oth) noexcept : ptr(oth.ptr) {
    oth.ptr = nullptr;
  }

  UniquePtr &operator=(UniquePtr &&oth) noexcept {
    if (this != &oth) {
      delete ptr;
      ptr = oth.ptr;
      oth.ptr = nullptr;
    }
    return *this;
  }

  ~UniquePtr() {
    delete ptr;
  }

  T &operator*() {
    return *ptr;
  }

  const T &operator*() const {
    return *ptr;
  }

  T *operator->() {
    return ptr;
  }

  const T *operator->() const {
    return ptr;
  }

  explicit operator bool() const {
    return ptr != nullptr;
  }

  T *get() const {
    return ptr;
  }

  void reset(T *raw = nullptr) {
    if (ptr != raw) {
      delete ptr;
      ptr = raw;
    }
  }

  T *release() {
    T *raw = ptr;
    ptr = nullptr;
    return raw;
  }
};

template <typename T>
class SharedPtr {
  struct Ctr {
    T *ptr;
    std::size_t num;
  };

  Ctr *blk;

  void clr() {
    if (blk != nullptr) {
      --blk->num;
      if (blk->num == 0) {
        delete blk->ptr;
        delete blk;
      }
      blk = nullptr;
    }
  }

public:
  SharedPtr() : blk(nullptr) {}

  explicit SharedPtr(T *raw) : blk(nullptr) {
    if (raw != nullptr) {
      try {
        blk = new Ctr{raw, 1};
      } catch (...) {
        delete raw;
        throw;
      }
    }
  }

  SharedPtr(const SharedPtr &oth) : blk(oth.blk) {
    if (blk != nullptr)
      ++blk->num;
  }

  SharedPtr &operator=(const SharedPtr &oth) {
    if (this != &oth) {
      if (oth.blk != nullptr)
        ++oth.blk->num;
      clr();
      blk = oth.blk;
    }
    return *this;
  }

  SharedPtr(SharedPtr &&oth) noexcept : blk(oth.blk) {
    oth.blk = nullptr;
  }

  SharedPtr &operator=(SharedPtr &&oth) noexcept {
    if (this != &oth) {
      clr();
      blk = oth.blk;
      oth.blk = nullptr;
    }
    return *this;
  }

  ~SharedPtr() {
    clr();
  }

  T &operator*() {
    return *blk->ptr;
  }

  const T &operator*() const {
    return *blk->ptr;
  }

  T *operator->() {
    return blk->ptr;
  }

  const T *operator->() const {
    return blk->ptr;
  }

  explicit operator bool() const {
    return blk != nullptr;
  }

  T *get() const {
    return blk == nullptr ? nullptr : blk->ptr;
  }

  std::size_t use_count() const {
    return blk == nullptr ? 0 : blk->num;
  }
};

#endif
