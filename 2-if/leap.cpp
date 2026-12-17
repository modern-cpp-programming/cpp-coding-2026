// File: leap.cpp

#include <format>
#include <iostream>

int main() {
  int year{};
  std::cin >> year;

  bool leap{false};

  leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);

  std::cout << std::boolalpha << leap;
  if (leap) {
    std::cout << std::format("{} is a leap year\n", year);
  } else {
    std::cout << std::format("{} is a common year\n", year);
  }

  return 0;
}
