#ifndef MINI_VECTOR_H
#define MINI_VECTOR_H

#include <cstddef>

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