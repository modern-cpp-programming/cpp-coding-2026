#include <algorithm>
#include <functional>

#include "mini-vector.h"

int main() {
  MiniVector words;
  words.emplace_back("cherry");
  words.emplace_back("apple");
  std::sort(words.begin(), words.end(), std::greater<TinyString>{});
  return 0;
}