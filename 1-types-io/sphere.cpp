// File: sphere.cpp

#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
  const double PI{3.14159};

  int radius{100};

  double surface_area{4 * PI * std::pow(radius, 2)};
  double volume{4.0 / 3 * PI * std::pow(radius, 3)};

  // TODO: using std::cout with manipulators,
  // left-aligned, with a fixed-point notation and a precision of 4 decimal places
  std::cout << std::left << std::fixed << std::setprecision(4);
  // field width of 15 characters, followed by a label
  std::cout << std::setw(15) << surface_area << " : surface_area\n";
  std::cout << std::setw(15) << volume << " : volume\n";

  return 0;
}
