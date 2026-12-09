#include <iostream>
#include <limits>
#include <utility>
#include <vector>

void ignoreLine() {
  std::cin.ignore(std::numeric_limits<std::streamsize>::max());
}

std::vector<int> getVector() {
  std::vector<int> result{};
  std::cout << "Enter numbers to add (use -1 to stop): ";
  while (true) {
    int val{};
    std::cin >> val;
    if (std::cin.fail()) {
      std::cin.clear();
      ignoreLine();
    }
    if (val == -1)
      break;
    result.push_back(val);
  }
  return result;
}
template <typename T>
std::pair<std::size_t, std::size_t> findMinMax(const std::vector<T> &arr) {
  std::pair<std::size_t, std::size_t> result{0, 0};
  T localMin{arr[0]};
  T localMax{arr[0]};
  for (std::size_t index{}; index < std::size(arr); ++index) {
    if (arr[index] < localMin) {
      result.first = index;
      localMin = arr[index];
    }
    if (arr[index] > localMax) {
      result.second = index;
      localMax = arr[index];
    }
  }
  return result;
}

template <typename T> void printResult(const std::vector<T> &arr) {
  std::cout << "With array ( ";
  for (auto i : arr) {
    std::cout << i << ", ";
  }
  std::pair index{findMinMax(arr)};
  std::cout << "):\n";
  std::cout << "The min element has index " << index.first << " and value "
            << arr[index.first] << '\n';
  std::cout << "The max element has index " << index.second << " and value "
            << arr[index.second] << '\n';
}

int main() {
  std::vector input{getVector()};

  printResult(input);
  std::cout << '\n';

  return 0;
}
