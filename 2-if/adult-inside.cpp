// File: declare-inside.cpp
// Way 2: years is declared inside each branch of the if statement.
// No leakage, but the two branches cannot share one variable.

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
