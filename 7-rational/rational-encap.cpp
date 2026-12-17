#include <compare>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <numeric>
#include <vector>
#include <compare>

class Rational {
public:
  Rational() : num_{0} { }

  Rational(int integer) : num_{integer} { }

  // int num{n}; int den{d};
  Rational(int num, int den) : num_{num}, den_{den} {
    normalize();
  };

  // Rational r{r1};
  Rational(const Rational& r) : num_{r.num_}, den_{r.den_} { }

  Rational& operator= (const Rational& other) {
    num_ = other.num_;
    den_ = other.den_;

    return *this;
  }

  // int get_num(const Rational* this)
  int get_num() const {
    // return (*this).num_;
    // *this.num_;
    // return this->num_;
    return num_;
  }

  int get_den() const {
    return den_;
  }

  void show() const {
    std::cout << num_ << '/' << den_;
  }

  double to_double() const {
    return static_cast<double>(num_) / den_;
  }

  // r += r1
  // (r += r1) += r2
  Rational& operator+=(const Rational& rhs) {
    const int new_num{this->num_ * rhs.den_ + rhs.num_ * den_};
    const int new_den{this->den_ * rhs.den_};

    num_ = new_num;
    den_ = new_den;

    normalize();

    return *this;
  }

  friend bool operator==(const Rational& lhs, const Rational& rhs) = default;
  friend std::strong_ordering operator<=>(
    const Rational& lhs,
    const Rational& rhs
  ) {
    const int lhs_val{lhs.num_ * rhs.den_};
    const int rhs_val{rhs.num_ * lhs.den_};

    return lhs_val <=> rhs_val;
  }

  // r1 + r2
  // r1.operator+(r2)
  // operator+(*this, r2)
  // Using the non-member function version instead
  // Rational operator+(const Rational& rhs) const {
  //   // (*this) += rhs;
  //   Rational r3{this->num_, this->den_};
  //   r3 += rhs;
  //   return r3;
  // }

  // r.operator+=(r1)
  // r += r1;
  // std::cout.operator<<(r)
  // std::cout << r;

  // r.operator<<(std::cout)
  // r << std::cout
  // operator<<(const Rational* this, cout) {

  // }

  // (r += r1) += r2
  // std::cout << r << r1 << r2;
  friend std::ostream& operator<<(std::ostream& os, const Rational& r);

private:
  void normalize() {
    if (den_ == 0) {
      throw std::invalid_argument("zero den");
    }

    const int g(std::gcd(num_, den_));
    if (g > 1) {
      num_ /= g;
      den_ /= g;
    }
  }

private:
  int num_;
  int den_{1};
};

// r3 = r1 + r2
// r3 = operator+(r1, r2)
Rational operator+(Rational lhs, const Rational& rhs) {
  lhs += rhs;
  return lhs;
}

// bool operator==(const Rational& lhs, const Rational& rhs) {
//   return lhs.get_den() == rhs.get_den() && lhs.get_num() == rhs.get_num();
// }

  std::ostream& operator<<(
    std::ostream& os,
    const Rational& r
  ) {
    return os << r.num_ << '/' << r.den_;
  }

int main() {
  Rational r{1, 2};
  std::cout << r.get_num() << '\n';

  const Rational r1{2, 3};
  std::cout << r1.get_num() << '\n';

  Rational r10{r1};

  // r + r1;
  // r.operator+(r1)
  r + r1;
  // r1.operator+(3)
  r1 + 3;
  // 3.operator+(r1)
  // 3 + r1;
  // operator+(3, r1)

  Rational r2{3, 4};
  // r += r1 += r2;    r: 1/2; r1: 2/3; r2: 3/4
  (r += r1) += r2;
  std::cout << r.get_num() << '\n';

  Rational r3{2, 4};
  if (r == r3) {
    std::cout << "r == r3\n";
  }
  if (r != r3) {
    std::cout << "r != r3\n";
  }

  // std::strong_ordering
  if ((r <=> r2) == std::strong_ordering::less) {
  }

  if (r < r2) {
  }

  // <; >, <=, >=, ==, !=
  // if (r < r2) {
  //   std::cout << "r < r2\n";
  // } else if (r > r2) {
  //   std::cout << "r > r2\n";
  // } else {
  //   std::cout << "r == r2\n";
  // }

  r.show();
  // std::cout (std::ostream&)
  // operator<<(std::cout, r)
  std::cout << r << '\t' << r1 << '\t' << r2 << '\n';

  // Rational r4{r};
  // std::cout << r4;

  // Rational r5{};
  // r5 = r;
  // std::cout << r5;

  std::vector<Rational> rationals{r, r1, r2, r3};
  for (int i = 0; i < rationals.size(); i++) {
    std::cout << rationals[i] << '\t';
  }
  std::cout << '\n';

  // foreach
  // range-based for
  for (auto r : rationals) {
    std::cout << r << '\t';
  }
  std::cout << '\n';

  // copy constructor
  Rational another{r};
  std::cout << r << '\t' << another << '\n';
  r+=r1;
  std::cout << r << '\t' << another << '\n';

  // copy assignment
  another = r1;
  // r3 = r1; r2 = r1
  r2 = r3 = r1;
}