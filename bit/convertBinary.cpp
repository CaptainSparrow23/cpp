#include <iostream>

int getBinary() {
  std::cout << "Enter a number between 0 and 255: ";
  int value{};
  std::cin >> value;
  return value;
};

void printBit(int bit) { std::cout << bit; }

int main() {
  int number{getBinary()};

  if (number >= 128) {
    number -= 128;
    printBit(1);
  } else {
    printBit(0);
  }
  if (number >= 64) {
    number -= 64;
    printBit(1);
  } else {
    printBit(0);
  }
  if (number >= 32) {
    number -= 32;
    printBit(1);
  } else {
    printBit(0);
  }
  if (number >= 16) {
    number -= 16;
    printBit(1);
  } else {
    printBit(0);
  }
  std::cout << " ";
  if (number >= 8) {
    number -= 8;
    printBit(1);
  } else {
    printBit(0);
  }
  if (number >= 4) {
    number -= 4;
    printBit(1);
  } else {
    printBit(0);
  }
  if (number >= 2) {
    number -= 2;
    printBit(1);
  } else {
    printBit(0);
  };
  if (number >= 1) {
    number -= 1;
    printBit(1);
  } else {
    printBit(0);
  }
  return 0;
}
