#include <iostream>
#include <utility>

#include "tiny-string.h"

template <class T>
class Box {
 public:
  void store(T&& value) { item_ = std::move(value); }

  template <class U>
  void store_forward(U&& value) { item_ = std::forward<U>(value); }

  const T& item() const { return item_; }

 private:
  T item_{};
};

int main() {
  Box<TinyString> box;
  TinyString text{"hello"};

  box.store_forward(text);
  std::cout << "after store_forward: text size = " << text.size()
            << ", item = " << box.item() << '\n';

  box.store(TinyString{"world"});
  std::cout << "after store(rvalue): item = " << box.item() << '\n';
  return 0;
}