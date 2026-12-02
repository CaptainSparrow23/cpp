#include <iostream>

using Degree = double;
using Radian = double;

namespace Constants {
constexpr Degree pi{3.14159};
}


Radian convertToRadian(Degree degrees) { return degrees * Constants::pi / 180; }

int main() {
  std::cout << "Enter a number of degrees: ";
  Degree degrees{};
  std::cin >> degrees;

  double radius{convertToRadian(degrees)};
  std::cout << degrees << " degrees is " << radius << " radians.\n";
  return 0;
}
