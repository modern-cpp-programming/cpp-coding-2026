#include "mini-vector.h"

#include <utility>

MiniVector::MiniVector(const MiniVector& other)
    : size_{other.size_}, data_{new TinyString[other.size_]{}} {
  for (std::size_t i{}; i < size_; ++i) {
    data_[i] = other.data_[i];
  }
}

MiniVector& MiniVector::operator=(const MiniVector& other) {
  if (this != &other) {
    MiniVector copy{other};
    std::swap(size_, copy.size_);
    std::swap(data_, copy.data_);
  }
  return *this;
}

MiniVector::MiniVector(MiniVector&& other) noexcept
    : size_{std::exchange(other.size_, 0)},
      data_{std::exchange(other.data_, nullptr)} {}

MiniVector& MiniVector::operator=(MiniVector&& other) noexcept {
  if (this != &other) {
    delete[] data_;
    size_ = std::exchange(other.size_, 0);
    data_ = std::exchange(other.data_, nullptr);
  }
  return *this;
}

MiniVector::~MiniVector() { delete[] data_; }

void MiniVector::push_back(TinyString value) {
  TinyString* fresh = new TinyString[size_ + 1]{};
  for (std::size_t i{}; i < size_; ++i) {
    fresh[i] = data_[i];
  }
  fresh[size_] = std::move(value);
  delete[] data_;
  data_ = fresh;
  ++size_;
}

TinyString& MiniVector::operator[](std::size_t index) noexcept {
  return data_[index];
}

const TinyString& MiniVector::operator[](std::size_t index) const noexcept {
  return data_[index];
}

std::size_t MiniVector::size() const noexcept { return size_; }