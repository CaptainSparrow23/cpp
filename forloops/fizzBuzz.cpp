#include <iostream>

void fizzBuzz(int x) {
  for (int i{1}; i <= x; ++i) {
    bool by3 = (i % 3 == 0);
    bool by5 = (i % 5 == 0);
    bool by7 = (i % 7 == 0);

    if (by3) {
        std::cout << "fizz";
    }
    if (by5) {
        std::cout << "buzz";
    }
    if (by7) {
        std::cout << "pop";
    }
    if (!by3 && !by5 && !by7) {
        std::cout << i;
    }
    std::cout << '\n';
  }
}

int main() {
  std::cout << "Enter an integer: ";
  int x = {};
  std::cin >> x;
  fizzBuzz(x);
  return 0;
}
