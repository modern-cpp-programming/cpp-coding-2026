#include <iostream>
#include <utility>

#include "mini-vector.h"
#include "tiny-string.h"

int main() {
  MiniVector words;
  words.push_back(TinyString{"alpha"});
  std::cout << "after 1: capacity >= 1? " << (words.capacity() >= 1) << '\n';

  words.push_back(TinyString{"beta"});
  words.push_back(TinyString{"gamma"});
  std::cout << "size = " << words.size()
            << ", capacity >= 4? " << (words.capacity() >= 4) << '\n';

  for (std::size_t i{}; i < words.size(); ++i) {
    std::cout << words[i] << ' ';
  }
  std::cout << '\n';

  words.reserve(8);
  std::cout << "after reserve(8): capacity >= 8? " << (words.capacity() >= 8)
            << ", size = " << words.size() << '\n';

  TinyString delta{"delta"};
  words.push_back(std::move(delta));
  std::cout << "delta size after move = " << delta.size() << '\n';
  std::cout << "empty? " << words.empty() << '\n';
  return 0;
}