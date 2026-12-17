// File: binary-search.cpp

#include <format>
#include <iostream>
#include <array>
#include <vector>

// c array
// int binary_search(const int dict[], int len, int key);
// // std::array
// int binary_search(const std::array<int, 10>& dict, int key);
// // std::vector
// int binary_search(const std::vector<int>& dict, int key);
// std::span
int binary_search(std::span<int> dict, int key);

int main() {
  const int dict[]{1, 1, 2, 3, 5, 8, 13, 21, 34, 55};
  std::array<int, 10> std_array_dict{1, 1, 2, 3, 5, 8, 13, 21, 34, 55};
  std::vector<int> std_vector_dict{1, 1, 2, 3, 5, 8, 13, 21, 34, 55};

  int key{};
  std::cin >> key;

  int index{binary_search(std_array_dict, 5)};
  int dict_index{binary_search(std_vector_dict, 5)};

  if (index == -1) {
    std::cout << "Not found!\n";
  } else {
    std::cout << std::format("The index of {} is {}.\n", key, index);
  }

  return 0;
}

// int dict[] => int* dict
// int binary_search(const int dict[], int len, int key) {
//   int low{0};
//   int high{len - 1};

//   while (low <= high) {
//     int mid{(low + high) / 2};

//     if (key > dict[mid]) {
//       low = mid + 1;
//     } else if (key < dict[mid]) {
//       high = mid - 1;
//     } else {  // key == dict[mid]
//       return mid;
//     }
//   }

//   return -1;
// }

// int binary_search(const std::array<int, 10>& dict, int key) {
//   int low{0};
//   int high = dict.size() - 1;

//   while (low <= high) {
//     int mid{(low + high) / 2};

//     if (key > dict[mid]) {
//       low = mid + 1;
//     } else if (key < dict[mid]) {
//       high = mid - 1;
//     } else {  // key == dict[mid]
//       return mid;
//     }
//   }

//   return -1;
// }

int binary_search(std::span<const int> dict, int key) {
  int low{0};
  int high = dict.size() - 1;

  while (low <= high) {
    int mid{(low + high) / 2};

    if (key > dict[mid]) {
      low = mid + 1;
    } else if (key < dict[mid]) {
      high = mid - 1;
    } else {  // key == dict[mid]
      return mid;
    }
  }

  return -1;
}