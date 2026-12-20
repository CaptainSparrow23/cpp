#include <iostream>
#include <numeric>

class Fraction {
public:
  explicit Fraction(int x, int y) : m_numerator{x}, m_denominator{y} {
    reduce();
  }
  int getNumerator() { return m_numerator; }
  int getDenonimator() { return m_denominator; }

  friend Fraction operator*(const Fraction &a, const Fraction &b);
  friend Fraction operator*(const Fraction &a, int b);
  friend Fraction operator*(int a, const Fraction &b);

  void reduce() {
    int gcd{std::gcd(m_numerator, m_denominator)};
    if (gcd) {
      m_numerator /= gcd;
      m_denominator /= gcd;
    }
  };

  void print() { std::cout << m_numerator << '/' << m_denominator << '\n'; }

private:
  int m_numerator{};
  int m_denominator{1};
};

Fraction operator*(const Fraction &a, const Fraction &b) {
  return Fraction{a.m_numerator * b.m_numerator,
                  a.m_denominator * b.m_denominator};
}

Fraction operator*(const Fraction &a, int b) {
  return Fraction{a.m_numerator * b, a.m_denominator};
}

Fraction operator*(int a, const Fraction &b) { return b * a; }

int main() {
  Fraction f1{2, 5};
  f1.print();

  Fraction f2{3, 8};
  f2.print();

  Fraction f3{f1 * f2};
  f3.print();

  Fraction f4{f1 * 2};
  f4.print();

  Fraction f5{2 * f2};
  f5.print();

  Fraction f6{Fraction{1, 2} * Fraction{2, 3} * Fraction{3, 4}};
  f6.print();

  Fraction f7{0, 6};
  f7.print();

  return 0;
}
