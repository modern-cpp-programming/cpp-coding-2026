// File: circle-format.cpp

#include <iostream>
#include <format>

int main() {
  int radius{10};

  double circumference{2 * 3.14159 * radius};
  double area{3.14159 * radius * radius};

  std::cout << std::format("circumference = {:.2f}\narea = {:.2f}\n", circumference, area);

  return 0;
}