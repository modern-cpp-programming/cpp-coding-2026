// string.cpp

#include <iostream>
#include <string>
#include <cstddef>
#include <cstring>
#include <utility>

void trace(const char* call, const char* arg, const char* value);

class String{
public:
  String(const char* text)
  : size_{std::strlen(text)},
    data_{new char[size_ + 1]} {
    std::memcpy(data_, text, size_ + 1);
    trace("Constructor", "text", text);
  }

  String(const String& other)
  : size_{other.size_},
    data_{new char[size_ + 1]} {
    std::memcpy(data_, other.data_, size_ + 1);
    trace("Copy Constructor", "other", other.data_);
  }

  String(String&& other) noexcept
   : size_{std::exchange(other.size_, 0)},
     data_{std::exchange(other.data_, nullptr)} {
    trace("Move Constructor", "other", "nullptr");
  }

  // lvalue reference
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

  // rvalue reference
  // prvalue: pure rvalue (temporary objects)
  // xvalue: eXpire lvalue
  // noexcept: no expection
  String& operator=(String&& other) noexcept {
    trace("Move Assignment", "other", other.data_);

    if (this != &other) {
      delete[] data_;
      size_ = std::exchange(other.size_, 0);
      data_ = std::exchange(other.data_, nullptr);

      // data_ = other.data_;
      // size_ = other.size_;
      // other.size_ = 0;
      // other.data_ = nullptr;
    }

    return *this;
  }

  ~String() {
    trace("Destructor", "data", data_ ? data_ : "(empty)");
    delete[] data_;
  }

  size_t size() const {
    return size_;
  }

  const char* c_str() const {
    return data_;
  }

private:
  friend String operator+(const String& lhs, const String& rhs);

  struct UninitializedTag { };

  // Size the buffer once; the characters are left uninitialized.
  String(UninitializedTag, std::size_t size)
    : size_{size},
      data_{new char[size_ + 1]} {
    std::cout << "Call Constructor (buffer of " << size << " chars)\n";
  }

  std::size_t size_{};
  char* data_{};
};

// Same shape as libc++'s __concatenate_strings:
// one allocation for both operands,
// two copies into it,
// return by value.
String operator+(const String& lhs, const String& rhs) {
  String result{String::UninitializedTag{}, lhs.size() + rhs.size()};

  std::memcpy(result.data_, lhs.data_, lhs.size_);
  std::memcpy(result.data_ + lhs.size_, rhs.data_, rhs.size_);
  result.data_[result.size_] = '\0';

  return result;
}

void swap(String& left, String& right) {
  String tmp{left};
  left = std::move(right);
  right = std::move(tmp);
}

int main() {
  // (1) value semantics of std::string
  // std::string first{"Modern C++"};
  // std::string second{first};

  // second[0] = 'm';

  // std::cout << "first : " << first << '\n';
  // std::cout << "second: " << second << '\n';

  // (2) String: ctor and dtor
  // char* c_str{"first"};
  // String first{c_str};

  // char c_str_1[] = {'f', 'i', 'r', 's', 't'};
  // String first_1{c_str_1};

  // (3) String: copy ctor
  // String first{"first"};
  // String second{first};

  // std::cout << first.c_str() << '\n';
  // std::cout << second.c_str() << '\n';

  // (3) String: copy assignment
  // String third{"third"};
  // String fourth{"fourth"};
  // third = fourth;
  // third = third;

  // std::cout << third.c_str() << '\n';
  // std::cout << fourth.c_str() << '\n';

  // (4) String: move ctor
  // String fifth{"fifth"};
  // String fifth_copy{std::move(fifth)};

  // (5) String: move assignment
  // String left{"left"};
  // String right{"right"};
  // swap(left, right);
  // std::cout << left.c_str() << '\n';
  // std::cout << right.c_str() << '\n';

  // String sixth{"sixth"};
  // sixth = String{"seventh"};
  // std::cout << sixth.c_str() << '\n';

  // (6) Guaranteed copy elision
  String eighth{String{"eighth"}};

  // String greeting{"hello, "};
  // String name{"world"};

  // enable/disable NRVO: -fno-elide-constructors
  // String message{greeting + name};

  // (7) operator[]

  return 0;
}

void trace(const char* call, const char* arg, const char* value) {
  std::cout << "Call " << call << " (" << arg << " = \"" << value << "\")\n";
}