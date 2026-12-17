#include "tiny-string.h"

#include <cstring>
#include <ostream>
#include <utility>

TinyString::TinyString() : TinyString("") {}

TinyString::TinyString(const char* text)
    : size_{std::strlen(text)}, data_{new char[size_ + 1]} {
  std::memcpy(data_, text, size_ + 1);
}

TinyString::TinyString(const TinyString& other) : TinyString(other.c_str()) {}

TinyString& TinyString::operator=(const TinyString& other) {
  if (this == &other) {
    return *this;
  }
  char* replacement = new char[other.size_ + 1];
  std::memcpy(replacement, other.c_str(), other.size_ + 1);

  delete[] data_;
  data_ = replacement;
  size_ = other.size_;
  return *this;
}

TinyString::TinyString(TinyString&& other) noexcept
    : size_{std::exchange(other.size_, 0)},
      data_{std::exchange(other.data_, nullptr)} {}

TinyString& TinyString::operator=(TinyString&& other) noexcept {
  if (this != &other) {
    delete[] data_;
    size_ = std::exchange(other.size_, 0);
    data_ = std::exchange(other.data_, nullptr);
  }
  return *this;
}

TinyString::~TinyString() { delete[] data_; }

const char* TinyString::c_str() const noexcept { return data_ ? data_ : ""; }

std::size_t TinyString::size() const noexcept { return size_; }

std::ostream& operator<<(std::ostream& os, const TinyString& text) {
  return os << text.c_str();
}
std::strong_ordering TinyString::operator<=>(const TinyString& other) const {
  int result = std::strcmp(c_str(), other.c_str());
  if (result < 0) {
    return std::strong_ordering::less;
  }
  if (result > 0) {
    return std::strong_ordering::greater;
  }
  return std::strong_ordering::equal;
}

bool TinyString::operator==(const TinyString& other) const {
  return std::strcmp(c_str(), other.c_str()) == 0;
}