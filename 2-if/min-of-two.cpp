// File: min-of-two.cpp

#include <format>
#include <iostream>

int main() {
  int a{};
  int b{};

  std::cin >> a >> b;

  // TODO: to compute min(a, b)
  int min{};
  if (a < b) {
    min = a;
  } else {
    min = b;
  }

  // min = a >= b ? b : a;

  std::cout << std::format("min({}, {}) = {}\n", a, b, min);

  return 0;
}
