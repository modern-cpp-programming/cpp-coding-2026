// File: leap-if-else.cpp

#include <format>
#include <iostream>

int main() {
  int year{};
  std::cin >> year;

  // TODO: test whether this year is a leap year
  bool leap{};
  if (year % 4 == 0) {
    if (year % 100 == 0) {
      if (year % 400 == 0) {
        leap = true;
      } else {
        leap = false;
      }
    } else {
      leap = true;
    }
  } else {
    leap = false;
  }

  std::cout << leap << "\n";

  return 0;
}
