#include <iostream>
#include <memory>
using namespace std;

class Fraction {
private:
  int m_numerator{0};
  int m_denominator{1};

public:
  Fraction(int numerator = 0, int denominator = 1)
      : m_numerator{numerator}, m_denominator{denominator} {}

  friend ostream &operator<<(ostream &out, const Fraction &f1) {
    out << f1.m_numerator << '/' << f1.m_denominator;
    return out;
  }
};

void printFraction(const Fraction *ptr) {
  if (ptr)
    cout << *ptr << '\n';
  else
    cout << "No fraction\n";
}

int main() {
  auto ptr{make_unique<Fraction>(3, 5)};

  printFraction(ptr.get());

  return 0;
}
