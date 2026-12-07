#include <iostream>
#include <string>
#include <string_view>
#include <vector>

template <typename T>
bool isValueInArray(const std::vector<T> &arr, const T &val) {
  for (const T &e : arr) {
    if (val == e) {
      return true;
    }
  }
  return false;
}

int main() {
  std::vector<std::string_view> names{"Alex",  "Betty", "Caroline", "Dave",
                                      "Emily", "Fred",  "Greg",     "Holly"};

  std::cout << "Enter a name: ";
  std::string input{};

  std::getline(std::cin >> std::ws, input);

  bool found{isValueInArray<std::string_view>(names, input)};

  if (found)
    std::cout << input << " was found.";
  else
    std::cout << input << " was not found.";
  return 0;
}
