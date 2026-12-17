#include <iostream>

int main() {
  int var_1{10};

  int* ptr_1{&var_1};
  *ptr_1 = 20;        // writing through int* is allowed
  // ptr_1 = NULL
  // ptr_1 = 0
  ptr_1 = nullptr;    // and the pointer itself can be rebound

  int var_2{30};

  // Pointer to const: the pointee is read-only through this pointer.
  int const* ptr_to_const{&var_2};
  // const int* ptr_to_const{&var_2};
  // *ptr_to_const = 200;
  var_2 = 200;

  // const pointer: the pointer itself cannot be rebound.
  int* const const_ptr{&var_2};
  *const_ptr = 200;
  // const_ptr = &var_1;

  // A const object can only be addressed by a pointer-to-const.

  // const pointer to const: neither rebinding nor writing is allowed.
  const int* const ptr_both{&var_2};

}
