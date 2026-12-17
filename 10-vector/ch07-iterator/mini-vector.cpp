#include "mini-vector.h"

#include <memory>
#include <utility>

MiniVector::MiniVector(const MiniVector& other)
    : size_{other.size_},
      capacity_{other.size_},
      data_{other.size_ == 0
                ? nullptr
                : std::allocator<TinyString>{}.allocate(other.size_)} {
  for (std::size_t i{}; i < size_; ++i) {
    std::construct_at(data_ + i, other.data_[i]);
  }
}

MiniVector& MiniVector::operator=(const MiniVector& other) {
  if (this != &other) {
    MiniVector copy{other};
    std::swap(size_, copy.size_);
    std::swap(capacity_, copy.capacity_);
    std::swap(data_, copy.data_);
  }
  return *this;
}

MiniVector::MiniVector(MiniVector&& other) noexcept
    : size_{std::exchange(other.size_, 0)},
      capacity_{std::exchange(other.capacity_, 0)},
      data_{std::exchange(other.data_, nullptr)} {}

MiniVector& MiniVector::operator=(MiniVector&& other) noexcept {
  if (this != &other) {
    release_storage();
    size_ = std::exchange(other.size_, 0);
    capacity_ = std::exchange(other.capacity_, 0);
    data_ = std::exchange(other.data_, nullptr);
  }
  return *this;
}

MiniVector::~MiniVector() { release_storage(); }

void MiniVector::release_storage() noexcept {
  for (std::size_t i{}; i < size_; ++i) {
    std::destroy_at(data_ + i);
  }
  if (data_ != nullptr) {
    std::allocator<TinyString>{}.deallocate(data_, capacity_);
  }
  data_ = nullptr;
  size_ = 0;
  capacity_ = 0;
}

void MiniVector::reserve(std::size_t new_capacity) {
  if (new_capacity <= capacity_) {
    return;
  }

  std::allocator<TinyString> allocator;
  TinyString* new_data = allocator.allocate(new_capacity);
  std::size_t built{};
  try {
    for (; built < size_; ++built) {
      std::construct_at(new_data + built,
                        std::move_if_noexcept(data_[built]));
    }
  } catch (...) {
    for (std::size_t i{}; i < built; ++i) {
      std::destroy_at(new_data + i);
    }
    allocator.deallocate(new_data, new_capacity);
    throw;
  }

  for (std::size_t i{}; i < size_; ++i) {
    std::destroy_at(data_ + i);
  }
  if (data_ != nullptr) {
    allocator.deallocate(data_, capacity_);
  }
  data_ = new_data;
  capacity_ = new_capacity;
}

void MiniVector::push_back(const TinyString& value) {
  if (size_ == capacity_) {
    reserve(capacity_ == 0 ? 1 : capacity_ * 2);
  }
  std::construct_at(data_ + size_, value);
  ++size_;
}

void MiniVector::push_back(TinyString&& value) {
  if (size_ == capacity_) {
    reserve(capacity_ == 0 ? 1 : capacity_ * 2);
  }
  std::construct_at(data_ + size_, std::move(value));
  ++size_;
}
TinyString& MiniVector::operator[](std::size_t index) noexcept {
  return data_[index];
}

const TinyString& MiniVector::operator[](std::size_t index) const noexcept {
  return data_[index];
}

std::size_t MiniVector::size() const noexcept { return size_; }

std::size_t MiniVector::capacity() const noexcept { return capacity_; }

bool MiniVector::empty() const noexcept { return size_ == 0; }
MiniVector::iterator MiniVector::begin() noexcept { return data_; }

MiniVector::iterator MiniVector::end() noexcept { return data_ + size_; }

MiniVector::const_iterator MiniVector::begin() const noexcept { return data_; }

MiniVector::const_iterator MiniVector::end() const noexcept {
  return data_ + size_;
}

MiniVector::const_iterator MiniVector::cbegin() const noexcept {
  return data_;
}

MiniVector::const_iterator MiniVector::cend() const noexcept {
  return data_ + size_;
}

MiniVector::reverse_iterator MiniVector::rbegin() noexcept {
  return reverse_iterator{end()};
}

MiniVector::reverse_iterator MiniVector::rend() noexcept {
  return reverse_iterator{begin()};
}

MiniVector::const_reverse_iterator MiniVector::rbegin() const noexcept {
  return const_reverse_iterator{end()};
}

MiniVector::const_reverse_iterator MiniVector::rend() const noexcept {
  return const_reverse_iterator{begin()};
}

MiniVector::const_reverse_iterator MiniVector::crbegin() const noexcept {
  return const_reverse_iterator{cend()};
}

MiniVector::const_reverse_iterator MiniVector::crend() const noexcept {
  return const_reverse_iterator{cbegin()};
}