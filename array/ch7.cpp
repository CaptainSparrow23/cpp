#include <iostream>

[[maybe_unused]] constexpr int a[3]{};

constexpr int p[]{0, 1, 4, 9};

int main() {
  while (true) {
    int input{};
    std::cout << "Etner a single digit integer, or -1 to quit: ";
    std::cin >> input;
    if (input == -1) {
      std::cout << "Bye";
      break;
    }
    bool perfect{};
    for (auto i : p) {
      if (input == i) {
        perfect = true;
      }
    }
    if (perfect) {
      std::cout << input << " is a perfect square\n";
    } else {
      std::cout << input << " is not a perfect square\n";
    }
  }
}
