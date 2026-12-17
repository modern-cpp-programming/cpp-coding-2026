#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <utility>

#include "mini-vector.h"
#include "rational.h"
#include "tiny-string.h"

template <class T>
void report(const char* label, const MiniVector<T>& values) {
  std::cout << label << ": size = " << values.size()
            << ", capacity >= size? " << std::boolalpha
            << (values.capacity() >= values.size()) << ", elements:";
  for (const T& value : values) {
    std::cout << ' ' << value;
  }
  std::cout << '\n';
}

int main() {
  MiniVector<int> numbers;
  numbers.push_back(3);
  numbers.push_back(1);
  numbers.push_back(2);
  std::sort(numbers.begin(), numbers.end());
  report("int", numbers);

  MiniVector<std::string> names;
  names.push_back(std::string{"alpha"});
  names.emplace_back("beta");
  report("std::string", names);

  MiniVector<TinyString> words;
  words.emplace_back("gamma");
  words.emplace_back("delta");
  std::sort(words.begin(), words.end(), std::greater<TinyString>{});
  report("TinyString", words);

  MiniVector<Rational> fractions;
  fractions.push_back(Rational{1, 2});
  fractions.emplace_back(3, 4);
  report("Rational", fractions);

  std::cout << "sizeof(MiniVector<int>) = " << sizeof(MiniVector<int>)
            << ", sizeof(MiniVector<std::string>) = "
            << sizeof(MiniVector<std::string>) << '\n';
  return 0;
}