// File: min-array-while.cpp

#include <iostream>

int main() {
  int numbers[5]{23, 56, 19, 11, 78};

  // TODO: to compute min(numbers)
  int min{numbers[0]};

  int i{1};
  while (i < 5) {
    if (numbers[i] < min) {
      min = numbers[i];
    }
    i++;
  }

  std::cout << "min = " << min << '\n';

  return 0;
}
