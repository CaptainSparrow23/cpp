#include <algorithm>
#include <iostream>
#include <utility>

int main() {
  int array[]{6, 3, 2, 9, 7, 1, 5, 4, 8};
  constexpr int length{static_cast<int>(std::ssize(array))};
  for (int y{}; y < length - 1; ++y) {
    bool sorted{};
    int end{length - y};
    for (int i{}; i < end - 1; ++i) {
      if (array[i] > array[i + 1]) {
        std::swap(array[i], array[i + 1]);
        if (!sorted)
          sorted = true;
      }
    }
    if (!sorted) {
      std::cout << "Early termination on " << y + 1 << '\n';
      break;
    }
  }
  for (auto i : array) {
    std::cout << i << ' ';
  }
  return 0;
}
