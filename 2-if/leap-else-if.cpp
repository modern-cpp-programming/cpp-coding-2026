// File: leap-nested.cpp
// The same logic as leap-elseif.cpp, but written with nested if-else
// instead of the else-if chain.

#include <format>
#include <iostream>

int main() {
  int year{};
  std::cin >> year;

  bool leap{false};
  // TODO: test whether this year is a leap year
  if (year % 4 != 0) {
    leap = false;
  } else {
    if (year % 100 != 0) {
      leap = true;
    } else {
      if (year % 400 != 0) {
        leap = false;
      } else {
        leap = true;
      }
    }
  }

  if (leap) {
    std::cout << std::format("{} is a leap year\n", year);
  } else {
    std::cout << std::format("{} is a common year\n", year);
  }

  return 0;
}
