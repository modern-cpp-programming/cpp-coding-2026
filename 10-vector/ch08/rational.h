#ifndef RATIONAL_H
#define RATIONAL_H

#include <compare>
#include <numeric>
#include <ostream>
#include <stdexcept>

// Header form of the Rational class from the previous lecture: the (int, int)
// constructor reduces the fraction, += and *= keep it reduced, and <=> / ==
// give the natural order the container examples sort and search with.
class Rational {
 public:
  Rational() : num_{0}, den_{1} {}

  Rational(int num, int den) : num_{num}, den_{den} { normalize(); }

  int num() const { return num_; }

  int den() const { return den_; }

  Rational& operator+=(const Rational& other) {
    num_ = num_ * other.den_ + other.num_ * den_;
    den_ = den_ * other.den_;
    normalize();
    return *this;
  }

  Rational& operator*=(const Rational& other) {
    num_ = num_ * other.num_;
    den_ = den_ * other.den_;
    normalize();
    return *this;
  }

  std::strong_ordering operator<=>(const Rational& other) const {
    const long long lhs = static_cast<long long>(num_) * other.den_;
    const long long rhs = static_cast<long long>(other.num_) * den_;
    if (lhs < rhs) {
      return std::strong_ordering::less;
    }
    if (lhs > rhs) {
      return std::strong_ordering::greater;
    }
    return std::strong_ordering::equal;
  }

  bool operator==(const Rational& other) const {
    return num_ == other.num_ && den_ == other.den_;
  }

 private:
  void normalize() {
    if (den_ == 0) {
      throw std::invalid_argument{"zero denominator"};
    }
    if (den_ < 0) {
      num_ = -num_;
      den_ = -den_;
    }
    const int g{std::gcd(num_, den_)};
    if (g > 1) {
      num_ /= g;
      den_ /= g;
    }
  }

  int num_;
  int den_;
};

inline std::ostream& operator<<(std::ostream& os, const Rational& value) {
  return os << value.num() << '/' << value.den();
}

#endif  // RATIONAL_H
