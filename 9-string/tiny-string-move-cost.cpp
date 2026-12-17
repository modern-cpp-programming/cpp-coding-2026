#include <cstddef>
#include <cstring>
#include <iostream>
#include <utility>

void trace(const char* call, const char* arg, const char* value) {
  std::cout << "Call " << call << " (" << arg << " = \"" << value << "\")\n";
}

class String {
public:
  explicit String(const char* text)
    : size_{std::strlen(text)},
      data_{new char[size_ + 1]} {
    std::memcpy(data_, text, size_ + 1);
    trace("Constructor", "text", text);
  }

  String(const String& other)
    : size_{other.size_},
      data_{new char[other.size_ + 1]} {
    std::memcpy(data_, other.data_, other.size_ + 1);
    trace("Copy Constructor", "other", other.data_);
  }

  String(String&& other) noexcept
    : size_{std::exchange(other.size_, 0)},
      data_{std::exchange(other.data_, nullptr)} {
    trace("Move Constructor", "other", data_ ? data_ : "(empty)");
  }

  String& operator=(String&& other) noexcept {
    if (this != &other) {
      delete[] data_;
      size_ = std::exchange(other.size_, 0);
      data_ = std::exchange(other.data_, nullptr);
      trace("Move Assignment", "other", data_ ? data_ : "(empty)");
    }
    return *this;
  }

  String& operator=(const String& other) {
    if (this == &other) {
      return *this;
    }

    char* replacement = new char[other.size_ + 1];
    std::memcpy(replacement, other.data_, other.size_ + 1);

    delete[] data_;
    data_ = replacement;
    size_ = other.size_;
    trace("Copy Assignment", "other", other.data_);
    return *this;
  }

  ~String() {
    trace("Destructor", "data", data_ ? data_ : "(empty)");
    delete[] data_;
  }

  const char* c_str() const noexcept {
    return data_;
  }

  std::size_t size() const noexcept {
    return size_;
  }

private:
  std::size_t size_{};
  char* data_{};
};

int main() {
  String text{"alpha"};

  text = String{"delta"};

  std::cout << "text: " << text.c_str() << '\n';
}
