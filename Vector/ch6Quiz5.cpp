#include <iostream>
#include <limits>
#include <vector>

template <typename T> T findMax(const std::vector<T> &arr) {
  T localMax{std::numeric_limits<T>::lowest()};
  if (arr.empty()) {
    return T{};
  }
  for (std::size_t index{}; index < arr.size(); ++index) {
    if (arr[index] > localMax) {
      localMax = arr[index];
    }
  }
  return localMax;
}

int main() {
  std::vector data1{84, 92, 76, 81, 56};
  std::cout << findMax(data1) << '\n';

  std::vector data2{-13.0, -26.7, -105.5, -14.8};
  std::cout << findMax(data2) << '\n';

  std::vector<int> data3{};
  std::cout << findMax(data3) << '\n';

  return 0;
}
