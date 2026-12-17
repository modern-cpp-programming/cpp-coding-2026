#include <iostream>

#include "bad-vector.h"

int main() {
  BadVector<int> values;
  values.push_back(1);
  values.push_back(2);
  std::cout << "size = " << values.size() << '\n';
  return 0;
}