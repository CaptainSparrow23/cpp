#include "Random.h"
#include <algorithm>
#include <iostream>

int getNumber() {
  std::cout << "Start where? ";
  int x{};
  std::cin >> x;
  return x;
}

int getValue() {
  std::cout << "How many? ";
  int x{};
  std::cin >> x;
  return x;
}
int main() {
  int start{getNumber()};
  int numOfVal{getValue()};
  int multiplier{Random::get(2, 4)};
  std::vector<int> list{};
  for (int i{start}; i < start + numOfVal; ++i) {
    list.push_back(i * i * multiplier);
  }
  std::cout << "I generated " << numOfVal
            << " square numbers. Do you know what each number is after "
               "mutiplying it by "
            << multiplier << "?\n";
  while (true) {
    std::cout << "> ";
    int guess{};
    std::cin >> guess;
    auto found{std::find(list.begin(), list.end(), guess)};
    if (found == list.end()) {
      auto closest{
          std::min_element(list.begin(), list.end(), [guess](const auto &a, const auto &b) {
            return std::abs(a - guess) < std::abs(b - guess);
          })};
      std::cout << guess << " is wrong! Try " << *closest << " next time.\n";
      break;
    } else {
      list.erase(found);
      if (list.empty()) {
        std::cout << "Nice! You found all the numbers, good job!\n";
        break;
      }
      std::cout << "Nice! " << list.size() << " number(s) left.\n";
    }
  }
  return 0;
}
