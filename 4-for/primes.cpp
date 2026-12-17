// File: primes.cpp

#include <iostream>

int main() {
  int n{};
  std::cin >> n;

  int count{};
  for (int i{2}; i <= n; i++) {
    // check whether i is prime
    bool is_prime{true};
    for (int j{2}; j <= i / j; j++) {
      if (i % j == 0) {
        is_prime = false;
        break;
      }
    }

    if (is_prime) {
      count++;
      // std::cout << i << ' ';
    }
  }

  std::cout << count;

  return 0;
}
