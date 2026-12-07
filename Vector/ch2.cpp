#include <iostream>
#include <vector>

int main() {
  std::vector v{'h', 'e', 'l', 'l', 'o'};
  std::cout << "The array has " << std::ssize(v) << " elements\n";
  std::cout << v.at(1) << v[1];

  return 0;
}

