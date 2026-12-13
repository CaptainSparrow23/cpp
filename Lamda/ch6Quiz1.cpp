#include <iostream>
#include <random>

struct Student {
  std::string name{};
  int points{};
};

constexpr std::array<Student, 8> arr{
    {{"Albert", 3},
     {"Ben", 5},
     {"Christine", 2},
     {"Dan", 8}, // Dan has the most points (8).
     {"Enchilada", 4},
     {"Francis", 1},
     {"Greg", 3},
     {"Hagrid", 5}}};

int main() {
  auto highest_score{std::max_element(arr.begin(), arr.end(),
                                      [](const auto &a, const auto &b) -> bool {
                                        return (a.points < b.points);
                                      })};

  std::cout << highest_score->name << " is the best student\n";

  return 0;
}
