// File: primes.cpp

#include <iostream>

// n: formal parameter
bool is_prime(int n);

int main() {
  int n{};
  std::cin >> n;

  for (int i{2}; i <= n; i++) {
    // i: actual argument
    // pass by value
    // i -> n: int n{i};
    if (is_prime(i)) {
      std::cout << i << ' ';
    }
  }
  std::cout << '\n';

  return 0;
}

bool is_prime(int n) { // int n{i};
  for (int j{2}; j <= n / j; j++) {
    if (n % j == 0) {
      return false;
    }
  }

  return true;
}