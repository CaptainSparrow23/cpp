#include <iostream>

int main() {
  int count = {1};

  while (count <= 5) {
    int inner{count};
    int space{5 - inner};
    while (space > 0) {
      std::cout << ' ' << ' ';
      --space;
    }
    while (inner > 0) {
      std::cout << inner << ' ';
      --inner;
    }
    ++count;
    std::cout << '\n';
  }
  return 0;
}
