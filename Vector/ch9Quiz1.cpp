#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

namespace Animals {
enum Type { chicken, dog, cat, elephant, duck, snake, max_type };

const std::vector legs{2, 4, 4, 4, 2, 0};
}; // namespace Animals

int main() {

  assert(std::size(Animals::legs) == Animals::max_type);

  std::cout << Animals::legs[Animals::elephant];

  return 0;
}
