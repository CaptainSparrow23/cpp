#include <array>
#include <iostream>

template <typename T, std::size_t N>
void printArray(const std::array<T, N> &arr) {
  std::size_t length{arr.size()};
  std::cout << "The array (";
  for (std::size_t i {}; i < length; ++i) {
    std::cout << ' ' << arr[i];
    if (i != length - 1)
    {
        std::cout << ',';
    }
  }
  std::cout << " )" << " has length " << length << std::endl;
}

int main() {
  constexpr std::array arr1{1, 4, 9, 16};
  printArray(arr1);

  constexpr std::array arr2{'h', 'e', 'l', 'l', 'o'};
  printArray(arr2);

  return 0;
}
