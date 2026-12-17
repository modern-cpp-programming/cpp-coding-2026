#ifndef BAD_VECTOR_H
#define BAD_VECTOR_H

#include <cstddef>

template <class T>
class BadVector {
 public:
  void push_back(const T& value);
  std::size_t size() const;

 private:
  std::size_t size_{};
};

#endif  // BAD_VECTOR_H