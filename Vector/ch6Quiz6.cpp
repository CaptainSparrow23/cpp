#include <cassert>
#include <iostream>
#include <string_view>
#include <vector>

void print(auto word) { std::cout << word; }

int main() {
  std::vector divisors{3, 5, 7, 11, 13, 17, 19};
  std::vector<std::string_view> words{"fizz", "buzz", "pop", "bang", "jazz", "pow", "boom"};

  assert(divisors.size() == words.size());

  std::size_t length{ divisors.size()};

  for (int i{1}; i <= 150; ++i) {
    bool fizz{};
    for (std::size_t j{}; j < length; ++j) {
      if (i % divisors[j] == 0) {
        print(words[j]);
        fizz = true;
      }
    }
    if (!fizz)
      print(i);
    std::cout << '\n';
  }
  return 0;
}
