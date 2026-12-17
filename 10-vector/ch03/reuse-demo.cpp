#include <iostream>

#include "tiny-string.h"

int main() {
  TinyString text{"shared"};
  std::cout << "from another program: " << text << " (" << text.size() << ")\n";
  return 0;
}