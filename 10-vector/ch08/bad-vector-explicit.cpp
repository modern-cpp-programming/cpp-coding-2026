#include "bad-vector.h"

template <class T>
void BadVector<T>::push_back(const T& value) {
  (void)value;
  ++size_;
}

template <class T>
std::size_t BadVector<T>::size() const {
  return size_;
}

// explicit instantiation: generate every member for int
template class BadVector<int>;