// File: stars.cpp
#include <iostream>

int main() {
  int lines{};
  std::cin >> lines;

  // TODO: print stars
  for(int i{0}; i < lines; i++) {
    // print (n - 1 - i) spaces
    for(int j{0}; j < lines - 1 - i; j++) {
      std::cout << ' ';
    }

    // print (2 * i + 1) stars
    for(int j{0}; j < 2 * i + 1; j++) {
      std::cout << '*';
    }
    std::cout << '\n';
  }

  return 0;
}
