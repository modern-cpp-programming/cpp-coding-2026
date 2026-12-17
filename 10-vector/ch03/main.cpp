#include <iostream>
#include <utility>

#include "mini-vector.h"
#include "tiny-string.h"

int main() {
  MiniVector words;
  words.push_back(TinyString{"alpha"});

  TinyString beta{"beta"};
  words.push_back(beta);
  std::cout << "beta still: " << beta << '\n';

  std::cout << "size = " << words.size() << '\n';
  for (std::size_t i{}; i < words.size(); ++i) {
    std::cout << words[i] << ' ';
  }
  std::cout << '\n';

  MiniVector copy{words};
  copy[0] = TinyString{"gamma"};
  std::cout << "words[0] = " << words[0] << ", copy[0] = " << copy[0] << '\n';

  MiniVector moved{std::move(copy)};
  std::cout << "moved size = " << moved.size()
            << ", copy size = " << copy.size() << '\n';
  return 0;
}