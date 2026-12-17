// File: digits-while.cpp
#include <iostream>

int main() {
    int n{};
    std::cin >> n;

    // TODO: compute the number of digits in n
    int count{0};
    if (n == 0) {
        count = 1; // Special case for 0
    } else {
        while (n > 0) {
            n /= 10;
            ++count;
        }
    }

    std::cout << "Number of digits: " << count << '\n';
    return 0;
}