#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int main() {
  std::vector<std::string> names;

  names.push_back("delta");
  names.push_back(std::string{"alpha"});
  names.emplace_back("charlie");
  names.emplace_back(3, 'z');

  std::cout << "size = " << names.size() << ", capacity >= size? "
            << std::boolalpha << (names.capacity() >= names.size()) << '\n';

  std::sort(names.begin(), names.end());
  for (const std::string& name : names) {
    std::cout << name << '(' << name.size() << ") ";
  }
  std::cout << '\n';

  auto pos{std::find(names.begin(), names.end(), std::string{"delta"})};
  std::cout << "index of delta = " << std::distance(names.begin(), pos) << '\n';

  std::cout << "sizeof(std::string) = " << sizeof(std::string)
            << ", sizeof(std::vector<std::string>) = "
            << sizeof(std::vector<std::string>) << '\n';
  return 0;
}