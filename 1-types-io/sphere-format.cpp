// File: sphere-format.cpp

#include <cmath>
#include <iomanip>
#include <iostream>
#include <format>

int main() {
  constexpr double PI{3.14159};

  int radius{100};

  double surface_area{4 * PI * std::pow(radius, 2)};
  double volume{4.0 / 3 * PI * std::pow(radius, 3)};

  std::cout << std::left << std::fixed << std::setprecision(4);
  std::cout << std::setw(15) << surface_area << " : surface_area\n";
  std::cout << std::setw(15) << volume << " : volume\n";

  // TODO: Use std::format to format the output instead of std::cout with manipulators.
  std::cout << std::format("{:<15.4f} : surface_area\n", surface_area);
  std::cout << std::format("{:<15.4f} : volume\n", volume);

  return 0;
}
