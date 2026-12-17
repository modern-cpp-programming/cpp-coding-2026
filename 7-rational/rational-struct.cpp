#include <iostream>
#include <string>

struct Rational {
// public:
  int num;
  int den;
};

Rational add(Rational r1, Rational r2);
void show(Rational r);

int main() {
  Rational r1{1, 2};
  Rational r2{.num = 2, .den = 4};

  r2.num = 3;
  r2.den = 4;

  Rational r{add(r1, r2)};
  show(r);
}

Rational add(Rational r1, Rational r2) {
  Rational r{0, 1};
  r.num = r1.num * r2.den + r2.num * r1.den;
  r.den = r1.den * r2.den;

  return r;
}

void show(Rational r) {
  std::cout << r.num << ' ' << r.den;
}