// File: next-day.cpp
// Input a date (year month day), print the next day's date.

#include <format>
#include <iostream>

int main() {
  // int year{};
  // int month{};
  // int day{};
  // std::cin >> year >> month >> day;

  // // TODO: to compute the next day
  // bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);

  // int days{};
  // if (month == 2) {
  //   days = leap ? 29 : 28;
  // } else if (month == 4 || month == 6 || month == 9 || month == 11) {
  //   days = 30;
  // } else {
  //   days = 31;
  // }

  // // day = day + 1;
  // // day += 1;
  // day++;  // ++day;

  // if (day > days) {
  //   month = month + 1;
  //   day = 1;
  // }

  // if (month > 12) {
  //   year = year + 1;
  //   month = 1;
  //   day = 1;
  // }

  int x{};
  int y{++x};

  std::cout << std::format("x: {}; y: {}\n", x, y);

  // std::cout << std::format("{}-{}-{}\n", year, month, day);
  return 0;
}
