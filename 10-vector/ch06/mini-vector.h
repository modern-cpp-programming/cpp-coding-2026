#ifndef MINI_VECTOR_H
#define MINI_VECTOR_H

#include <cstddef>
#include <memory>
#include <utility>

#include "tiny-string.h"

class MiniVector {
 public:
  MiniVector() = default;
  MiniVector(const MiniVector& other);
  MiniVector& operator=(const MiniVector& other);
  MiniVector(MiniVector&& other) noexcept;
  MiniVector& operator=(MiniVector&& other) noexcept;
  ~MiniVector();

  void reserve(std::size_t new_capacity);
  void push_back(const TinyString& value);
  void push_back(TinyString&& value);

  template <class... Args>
  TinyString& emplace_back(Args&&... args) {
    if (size_ == capacity_) {
      reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    TinyString* slot = data_ + size_;
    std::construct_at(slot, std::forward<Args>(args)...);
    ++size_;
    return *slot;
  }

  TinyString& operator[](std::size_t index) noexcept;
  const TinyString& operator[](std::size_t index) const noexcept;

  std::size_t size() const noexcept;
  std::size_t capacity() const noexcept;
  bool empty() const noexcept;

 private:
  void release_storage() noexcept;

  std::size_t size_{};
  std::size_t capacity_{};
  TinyString* data_{};
};

#endif  // MINI_VECTOR_H