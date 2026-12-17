// File: hello.cpp
// Author: hfwei
// Date: Sep. 12, 2026

// io: input/output
// header file for input/output stream objects
#include <iostream>
// using namespace std; // "using" directive is not recommended in header files, but is acceptable in source files
// using std::cout;
// using std::endl;

/*
 * "main" is a function which accepts no arguments (thus "()" here)
 * and returns an integer (thus "int" here).
 * In C++, the idiomatic form is "int main()" (no "(void)").
 * std: standard library namespace
 */
int main() { // single-line comments can be put here
    std::cout << "Hello World\nHello World" << 42 << std::endl << "Hello World" << std::endl; // single-line comments can be put here

    return 0;
}