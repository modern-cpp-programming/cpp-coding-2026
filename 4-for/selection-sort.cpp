// File: selection-sort.cpp

#include <iostream>

int main() {
  constexpr int LEN{20};
  int numbers[LEN]{}; // std::array

  int len{0};
  // TODO: input
  // EOF: end of file
  while (len < LEN && std::cin >> numbers[len]) { // std::cin >> i >> j;
    len++;
  }

  // Print the numbers before sorting.
  for (int i{0}; i < len; i++) {
    std::cout << numbers[i] << ' ';
  }
  std::cout << '\n';

  // TODO: Selection sort.
  for (int i{0}; i < len; i++) {
    // find min in [i .. len - 1]
    int min_num{numbers[i]};
    int min_index{i};

    for (int j{i + 1}; j < len; j++) {
      if (numbers[j] < min_num) {
        min_num = numbers[j];
        min_index = j;
      }
    }

    // swap numbers[i] and numbers[min_index]
    int temp{numbers[i]};
    numbers[i] = numbers[min_index];
    numbers[min_index] = temp;
  }

  // Print the numbers after sorting.
  for (int i{0}; i < len; i++) {
    std::cout << numbers[i] << ' ';
  }
  std::cout << '\n';

  return 0;
}