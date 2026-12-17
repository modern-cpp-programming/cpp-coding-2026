// File: stars.cpp
#include <iostream>

void print_char(int count, char ch);
// void print_jzt(int lines);
void print_jzt(int lines, char ch = '*');

int main() {
  int lines{};
  std::cin >> lines;

  print_jzt(lines);
  print_jzt(lines, '+');

  return 0;
}

void print_char(int count, char ch) {
  for (int i{0}; i < count; i++) {
    std::cout << ch;
  }
}

// void print_jzt(int lines) {
//   for (int i{0}; i < lines; i++) {
//     print_char(lines - 1 - i, ' ');
//     print_char(2 * i + 1, '*');

//     std::cout << '\n';
//   }
// }

void print_jzt(int lines, char ch) {
  for (int i{0}; i < lines; i++) {
    print_char(lines - 1 - i, ' ');
    print_char(2 * i + 1, ch);

    std::cout << '\n';
  }
}