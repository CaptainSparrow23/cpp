#include <iostream>

int getValue();
char getOperator();
void calculate(int x, int y, char z);

int main() {
  int a{getValue()};
  int b{getValue()};
  char op{getOperator()};

  calculate(a, b, op);

  return 0;
}

void calculate(int x, int y, char z) {
  switch (z) {
  case '+':
    std::cout << x + y << std::endl;
    return;
  case '-':
    std::cout << x - y << std::endl;
    return;
  case '*':
    std::cout << x * y << std::endl;
    return;
  case '/':
    std::cout << x / y << std::endl;
    return;
  case '%':
    std::cout << x % y << std::endl;
    return;
  default:
    std::cout << "Invalid operator!!!" << std::endl;
    return;
  }
}

int getValue() {
  std::cout << "Enter an integer: ";
  int x{};
  std::cin >> x;
  return x;
}

char getOperator() {
  std::cout << "Enter an operator: ";
  char x{};
  std::cin >> x;
  return x;
}
