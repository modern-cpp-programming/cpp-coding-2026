#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <iterator>
#include <type_traits>
#include <utility>

#include "mini-vector.h"
#include "tiny-string.h"

static_assert(std::is_same_v<MiniVector::iterator, TinyString*>);
static_assert(std::is_same_v<MiniVector::const_iterator, const TinyString*>);

int main() {
  MiniVector words;
  words.emplace_back("cherry");
  words.emplace_back("apple");
  words.emplace_back("banana");

  for (const TinyString& word : words) {
    std::cout << word << ' ';
  }
  std::cout << '\n';

  std::sort(words.begin(), words.end(), std::greater<TinyString>{});
  for (auto it{words.begin()}; it != words.end(); ++it) {
    std::cout << *it << ' ';
  }
  std::cout << '\n';

  auto pos = std::find(words.begin(), words.end(), TinyString{"banana"});
  std::cout << "index of banana = "
            << std::distance(words.begin(), pos) << '\n';

  for (auto it{words.rbegin()}; it != words.rend(); ++it) {
    std::cout << *it << ' ';
  }
  std::cout << '\n';
  std::cout << "begin/end distance = " << std::distance(words.begin(), words.end())
            << " (size = " << words.size() << ")" << '\n';
  return 0;
}