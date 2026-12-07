#include <iostream>
#include <limits>
#include <vector>

template <typename T> void printArray(const std::vector<T> &arr) {
  for (std::size_t i{}; i < arr.size(); ++i) {
    std::cout << arr[i] << ' ';
  }
}

void ignoreLine() {
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool clearFailedExtraction() {
  if (!std::cin) {
    if (std::cin.eof()) {
      std::exit(0);
    }
    std::cin.clear();
    ignoreLine();
    return true;
  }
  return false;
}
template <typename T> int findIndex(const std::vector<T> &arr, T x) {
  for (std::size_t i{}; i < arr.size(); ++i) {
    if (arr[i] == x) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

int main() {
  std::vector arr{4.4, 6.6, 7.7, 3.3, 8.8, 2.2, 1.1, 9.9};

  double x{};

  while (true) {
    std::cout << "Enter a number between 1 and 9: ";
    std::cin >> x;
    if (clearFailedExtraction()) {
      continue;
    }
    ignoreLine();
    if (x >= 1.0 && x <= 9.9) {
      break;
    }
  }

  printArray(arr);

  int index{findIndex(arr, x)}; 

  std::cout << '\n';

  std::cout << "The number " << x;
  if (index != -1) {
    std::cout << " has index " << index;
  } else {
    std::cout << " was not found ";
  }

  return 0;
}
