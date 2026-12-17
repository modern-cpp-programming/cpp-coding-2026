#ifndef TINY_STRING_H
#define TINY_STRING_H

#include <compare>
#include <cstddef>
#include <iosfwd>

class TinyString {
 public:
  TinyString();
  explicit TinyString(const char* text);
  TinyString(const TinyString& other);
  TinyString& operator=(const TinyString& other);
  TinyString(TinyString&& other) noexcept;
  TinyString& operator=(TinyString&& other) noexcept;
  ~TinyString();

  const char* c_str() const noexcept;
  std::size_t size() const noexcept;

  std::strong_ordering operator<=>(const TinyString& other) const;
  bool operator==(const TinyString& other) const;

 private:
  std::size_t size_{};
  char* data_{};
};

std::ostream& operator<<(std::ostream& os, const TinyString& text);

#endif  // TINY_STRING_H