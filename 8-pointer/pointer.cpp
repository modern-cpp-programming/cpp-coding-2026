#include <iostream>

int main() {
  // Sentence 1: a variable has its type, value, and address.
  int raduis_1{100};
  int raduis_2{200};
  // &: address-of operator
  std::cout << raduis_1 << '\t' << &raduis_1 << "\n";

  // Sentence 2: the same variable appears as an lvalue or an rvalue.
  raduis_1 = 200;
  raduis_1 = raduis_2;
  raduis_1 = raduis_1 + 200;

  // Sentence 3: a pointer is a variable that contains the address of a variable.
  // type: int*; value: &raduis_1; address
  int* raduis_1_ptr{&raduis_1};
  // raduis_1_ptr = &raduis_1_ptr;

  int* raduis_2_ptr{&raduis_2};

  raduis_1_ptr = raduis_2_ptr;

  // Sentence 4: *ptr can occur in any context where var could.
  // (*raduis_1_ptr) vs. raduis_1
  double area = 3.14 * raduis_1 * (*raduis_1_ptr);

  // A pointer variable is itself an object, so another pointer can point to it.
  int** ptr{&raduis_1_ptr};
  // *ptr vs. raduis_1_ptr
  // **ptr vs. *raduis_1_ptr vs. raduis_1
}
