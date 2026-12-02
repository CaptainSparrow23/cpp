#include <iostream>
#include <string_view>
#include <sys/syslimits.h>

struct Cat {
  std::string_view name{"cat"};
  int numlegs{4};
};
struct Dog {
  std::string_view name{"dog"};
  int numlegs{4};
};
struct Chicken {
  std::string_view name{"chicken"};
  int numlegs{2};
};
struct Snake {
  std::string_view name{"snake"};
  int numLegs{0};
};

int main() {
  constexpr Snake animal;

  std::cout << "a " << animal.name << " has " << animal.numLegs << " legs.\n";

  return 0;
}
