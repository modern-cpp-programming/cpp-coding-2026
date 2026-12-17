#include <iostream>
#include <utility>

#include "tiny-string.h"

template <class... Args>
TinyString by_move(Args&&... args) {
  return TinyString{std::move(args)...};
}

template <class... Args>
TinyString by_forward(Args&&... args) {
  return TinyString{std::forward<Args>(args)...};
}

int main() {
  TinyString text{"hello"};
  TinyString copied = by_move(text);
  std::cout << "after by_move: text size = " << text.size()
            << ", copied = " << copied << '\n';

  TinyString other{"world"};
  TinyString forwarded = by_forward(other);
  std::cout << "after by_forward: other size = " << other.size()
            << ", forwarded = " << forwarded << '\n';
  return 0;
}