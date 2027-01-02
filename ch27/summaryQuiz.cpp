#include <iostream>
#include <stdexcept>
#include <exception>

class Fraction {
private:
  int m_numerator{0};
  int m_denominator{1};

public:
  Fraction() = default;
  Fraction(int x, int y) : m_numerator{x}, m_denominator{y} {
    if (y == 0)
      throw std::runtime_error("Function denominator cannot be zero");
  };
  friend std::ostream &operator<<(std::ostream &out, const Fraction &fraction) {
    out << fraction.m_numerator << "/" << fraction.m_denominator;
    return out;
  }
};

int main() {
  int numerator;
  int denominator;

  try {
    std::cout << "Enter a numerator: ";
    std::cin >> numerator;
    std::cout << "Enter a denominator: ";
    std::cin >> denominator;
    Fraction fraction{numerator, denominator};
    std::cout << fraction << "\n";
  } catch (const std::exception &exception) {
    std::cout << exception.what() << '\n';
  }

  return 0;
}
