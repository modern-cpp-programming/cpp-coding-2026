#ifndef MINI_VECTOR_H
#define MINI_VECTOR_H

#include <cstddef>
#include <iterator>
#include <memory>
#include <utility>

#include "tiny-string.h"

class MiniVector {
 public:
  using value_type = TinyString;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  using reference = TinyString&;
  using const_reference = const TinyString&;
  using pointer = TinyString*;
  using const_pointer = const TinyString*;
  using iterator = TinyString*;
  using const_iterator = const TinyString*;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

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

  iterator begin() noexcept;
  iterator end() noexcept;
  const_iterator begin() const noexcept;
  const_iterator end() const noexcept;
  const_iterator cbegin() const noexcept;
  const_iterator cend() const noexcept;
  reverse_iterator rbegin() noexcept;
  reverse_iterator rend() noexcept;
  const_reverse_iterator rbegin() const noexcept;
  const_reverse_iterator rend() const noexcept;
  const_reverse_iterator crbegin() const noexcept;
  const_reverse_iterator crend() const noexcept;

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