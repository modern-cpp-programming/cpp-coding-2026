// File: plus-format.cpp

#include <iostream>
#include <format>

int main() {
  int a{5};
  int b{6};
  
  std::cout << std::format("{} + {} = {}\n", a, b, a + b);
}