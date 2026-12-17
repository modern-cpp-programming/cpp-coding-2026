#include <iostream>
#include <utility>

#include "mini-vector.h"
#include "tiny-string.h"

int main() {
  MiniVector words;

  TinyString beta{"beta"};
  words.push_back(beta);
  std::cout << "after copy: beta = " << beta << '\n';

  words.push_back(TinyString{"gamma"});

  TinyString delta{"delta"};
  words.push_back(std::move(delta));
  std::cout << "after move: delta size = " << delta.size() << '\n';

  for (std::size_t i{}; i < words.size(); ++i) {
    std::cout << words[i] << ' ';
  }
  std::cout << '\n';
  return 0;
}