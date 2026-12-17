// File: leap.cpp

#include <format>
#include <iostream>

bool is_leap_year(int year);

int main() {
  int year{};
  std::cin >> year;

  if (is_leap_year(year)) {
    std::cout << std::format("{} is a leap year\n", year);
  } else {
    std::cout << std::format("{} is a common year\n", year);
  }

  return 0;
}

bool is_leap_year(int year) {
  return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));

  // if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
  //   return true;
  // }

  // return false;
}