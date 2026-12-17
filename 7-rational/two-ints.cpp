#include <iostream>

// std::pair
void add(int num_1, int den_1, int num_2, int den_2, int& num_3, int& den_3);
void show(int num, int den);

int main() {
  int num_1{1};
  int den_1{2};

  int num_2{2};
  int den_2{4};

  int num_3{};
  int den_3{1};

  add(num_1, den_1, num_2, den_2, num_3, den_3);
  show(num_3, den_3);
}

void add(int num_1, int den_1, int num_2, int den_2, int& num_3, int& den_3) {
  num_3 = num_1 * den_2 + num_2 * den_1;
  den_3 = den_1 * den_2;
}

void show(int num, int den) {
  std::cout << num << ' ' << den;
}