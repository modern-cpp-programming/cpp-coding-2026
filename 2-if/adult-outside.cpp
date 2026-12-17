// File: declare-outside.cpp

#include <format>
#include <iostream>

int main() {
  int age{};
  std::cin >> age;

  if (int years = age - 18; years >= 0) {
    int a = 0;
    std::cout << std::format("adult ({} year(s))\n", years);
  } else {
    std::cout << std::format("adult in {} year(s)\n", -years);
  }

    // a = 10;
  // if (years >= 60) {
  //   std::cout << std::format("senior\n");
  // }

  return 0;
}