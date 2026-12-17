// File: palindrome-for.cpp
#include <format>
#include <iostream>
#include <string>

bool is_palindrome(const std::string& s);

int main() {
  std::string str{};
  std::cin >> str;

  str[0] = 'x';
  if (is_palindrome(str)) {
    std::cout << std::format("{} is a palindrome.\n", str);
  } else {
    std::cout << std::format("{} is not a palindrome.\n", str);
  }

  return 0;
}

// void swap(int left, int right);
bool is_palindrome(const std::string& s) {
  // std::string s{str};
  // std::string& s{str};
  for (std::size_t left{0}, right{s.size() - 1}; left < right; ++left, --right) {
    if (s.at(left) != s.at(right)) {
      return false;
    }
  }

  return true;
}