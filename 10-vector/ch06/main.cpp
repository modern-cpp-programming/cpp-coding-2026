#include <iostream>
#include <utility>

#include "mini-vector.h"
#include "tiny-string.h"

int main() {
  MiniVector words;

  words.emplace_back("epsilon");
  std::cout << "after emplace_back(\"epsilon\"): " << words[0]
            << ", size = " << words[0].size() << '\n';

  TinyString zeta{"zeta"};
  words.emplace_back(std::move(zeta));
  std::cout << "after emplace_back(std::move(zeta)): zeta size = "
            << zeta.size() << '\n';

  words.emplace_back();
  std::cout << "after emplace_back(): last size = " << words[2].size()
            << ", count = " << words.size() << '\n';

  words.emplace_back("eta") = TinyString{"theta"};
  std::cout << "after assign to returned reference: " << words[3] << '\n';

  for (std::size_t i{}; i < words.size(); ++i) {
    std::cout << '[' << words[i] << ']';
  }
  std::cout << '\n';
  return 0;
}