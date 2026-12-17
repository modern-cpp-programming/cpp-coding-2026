// File: josephus-vector-int.cpp
#include <cstddef>
#include <format>
#include <iostream>
#include <vector>

int main() {
  int n{};
  std::cin >> n;  // We assume that n >= 1

  for (int number{2}; number <= n; number++) {
    std::vector<int> soldiers;
    for (int i{1}; i <= number; i++) {
      soldiers.push_back(i);
    }

    int victim{1};
    // TODO: Play the game.
    while (soldiers.size() > 1) {
      // remove the victim from the vector
      soldiers.erase(soldiers.begin() + victim);

      // find the next victim to kill
      victim = (victim + 1) % soldiers.size();
    }

    std::cout << std::format("{} : {}\n", number, soldiers.front());
  }

  return 0;
}