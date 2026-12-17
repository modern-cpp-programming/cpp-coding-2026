// File: min-of-three.cpp

#include <format>
#include <iostream>

int main() {
  int a{};
  int b{};
  int c{};

  std::cin >> a >> b >> c;

  int min{};
  // TODO: to compute min(a, b, c)
  if (a > b) {
    if (b > c) {
      min = c;
    } else {
      min = b;
    }
  } else {  // a <= b
    if (a > c) {
      min = c;
    } else {
      min = a;
    }
  }

  std::cout << std::format("min({}, {}, {}) = {}\n", a, b, c, min);

  return 0;
}
