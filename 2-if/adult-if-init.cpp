// File: if-init.cpp
// Way 3: if statement with initializer (C++17).
// The scope of years covers the whole if-else statement,
// and ends right after it.

#include <format>
#include <iostream>

int main() {
  int age{};
  std::cin >> age;

  int years = age - 18;
  if (years >= 0) {
    std::cout << std::format("adult ({} year(s))\n", years);
  } else {
    std::cout << std::format("adult in {} year(s)\n", -years);
  }

  if (years >= 60) {
    std::cout << std::format("senior\n");
  }

  return 0;
}
