#include <iostream>

class Fraction {
public:
  explicit Fraction(int num = 0, int dem = 1) : numerator{num}, denominator{dem} {}
  
  void getNumerator() {
    std::cout << "Enter a value for a numerator: ";
    std::cin >> numerator;
    return;
  }

  void getDenominator() {
    std::cout << "Enter a value of denominator: ";
    std::cin >> denominator;
    return;
  }

  void getFraction() {
    getNumerator();
    getDenominator();
  }
  
  void printFraction() const {
    std::cout << numerator << "/" << denominator << '\n';
  }

  Fraction multiply(const Fraction &fraction) const {
    return Fraction{numerator * fraction.numerator,
                    denominator * fraction.denominator};
  }

private:
  int numerator{0};
  int denominator{1};
};

int main() {
  Fraction f1{};
  f1.getFraction();

  Fraction f2{};
  f2.getFraction();

  std::cout << "Your fractions multiplied together: ";

  f1.multiply(f2).printFraction();
}
