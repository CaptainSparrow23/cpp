#include <iostream>
#include <numeric>

class Fraction {
public:
  Fraction(int numerator = 0, int denominator = 1)
      : m_numerator(numerator), m_denominator(denominator) {
    reduce();
  };
  int getNumerator() { return m_numerator; }
  int getDenominator() { return m_denominator; }

  friend std::istream &operator>>(std::istream &in, Fraction &f);
  friend std::ostream &operator<<(std::ostream &out, const Fraction &f);
  friend Fraction operator*(const Fraction &a, const Fraction &b);

  void reduce() {
    int gcd{std::gcd(m_numerator, m_denominator)};
    if (gcd) {
      m_numerator /= gcd;
      m_denominator /= gcd;
    }
  }

private:
  int m_numerator{0};
  int m_denominator{1};
};
Fraction operator*(const Fraction &a, const Fraction &b) {
  return Fraction{a.m_numerator * b.m_numerator,
                  a.m_denominator * b.m_denominator};
};

std::ostream &operator<<(std::ostream &out, const Fraction &f) {
  out << f.m_numerator << '/' << f.m_denominator;
  return out;
}
std::istream &operator>>(std::istream &in, Fraction &f) {
  int numerator{};
  char dash{};
  int denominator{};
  in >> numerator >> dash >> denominator;
  if (denominator == 0) {
    in.setstate(std::ios_base::failbit);
  }
  f = in ? Fraction{numerator, denominator} : Fraction{};
  return in;
}

int main() {
  Fraction f1{};
  std::cout << "Enter fraction 1: ";
  std::cin >> f1;

  Fraction f2{};
  std::cout << "Enter fraction 2: ";
  std::cin >> f2;

  std::cout << f1 << " * " << f2 << " is " << f1 * f2
            << '\n'; // note: The result of f1 * f2 is an r-value

  return 0;
}
