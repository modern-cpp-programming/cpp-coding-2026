// File: selection-sort.cpp
#include <iostream>
#include <utility>
#include <array>

void swap(int& left, int& right);

// c array: int numbers[] => int* numbers
// std::array
int index_of_min(const int numbers[], int len, int start);
int index_of_min(std::array<int, 9> numbers, int start);

int main() {
  // int x{0};
  // int& y{x};
  // y = 1;

  // int z{3};
  // y = z;

  // constexpr int LEN{20};
  // int numbers[LEN]{};

  // int len{0};
  // while (len < LEN && std::cin >> numbers[len]) {
  //   ++len;
  // }

  int numbers[]{36, 72, 98, 13, 29, 52, 87, 66, 51};
  int len{sizeof(numbers)/sizeof(numbers[0])};
  // numbers.size();

  std::array<int, 9> std_array_numbers{36, 72, 98, 13, 29, 52, 87, 66, 51};

  for (int i{0}; i < len; i++) {
    std::cout << numbers[i] << ' ';
  }
  std::cout << '\n';

  // Selection sort.
  for (int i{0}; i < len; i++) {
    int min_index{index_of_min(numbers, len, i)};
    std::swap(numbers[i], numbers[min_index]);
    // Now numbers[0 .. i] contains the correct elements.
  }
  // Now numbers[0 .. len-1] is sorted.

  for (int i{0}; i < len; i++) {
    std::cout << numbers[i] << ' ';
  }
  std::cout << '\n';

  return 0;
}


// numbers[i] = 10;
// numbers[min_index] = 20;
// void swap(int& left, int& right) {
//   // int& left{numbers[i]};
//   // int& right{numbers[min_index]};
//   int temp{left};
//   left = right;
//   right = temp;
// }

// Find the minimum of numbers[start .. len-1].
int index_of_min(const int numbers[], int len, int start) {
    int min{numbers[start]};
    int min_index{start};

    for (int j{start + 1}; j < len; j++) {
      if (numbers[j] < min) {
        min = numbers[j];
        min_index = j;
      }
    }

    return min_index;
}

int index_of_min(std::array<int, 9> numbers, int start) {
    int min{numbers[start]};
    int min_index{start};

    for (int j{start + 1}; j < numbers.size(); j++) {
      if (numbers[j] < min) {
        min = numbers[j];
        min_index = j;
      }
    }

    return min_index;
}