// File: digits-do-while.cpp
#include <iostream>

int main() {
    int n{};
    std::cin >> n;

    // TODO: compute the number of digits in n
    int count{0};
    do {
        n /= 10;
        ++count;
    } while (n > 0);

    std::cout << "Number of digits: " << count << '\n';
    return 0;
}