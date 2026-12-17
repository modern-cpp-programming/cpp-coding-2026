// File: palindrome-for.cpp
#include <format>
#include <iostream>
#include <string>

int main() {
  std::string s{};
  std::cin >> s;

  // TODO: for version
  std::size_t left{0};
  std::size_t right{s.size() - 1};   // s is not empty, so no underflow here
  bool is_palindrome{true};

  while (left < right) {
    if (s.at(left) != s.at(right)) {
      is_palindrome = false;
      break;
    }
    ++left;
    --right;
  }

  if (is_palindrome) {
    std::cout << std::format("{} is a palindrome.\n", s);
  } else {
    std::cout << std::format("{} is not a palindrome.\n", s);
  }

  return 0;
}
