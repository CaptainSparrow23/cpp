#include <array>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>

namespace Animal {
enum Type { chicken, dog, cat, elephant, duck, snake, max_animal };
using namespace std::string_view_literals;
constexpr std::array animals{"chicken"sv,  "dog"sv,  "cat"sv,
                             "elephant"sv, "duck"sv, "snake"sv};
static_assert(animals.size() == max_animal);
struct Data {
  Animal::Type name{};
  int legs{};
  std::string_view sound{};
};

constexpr std::array<Data, animals.size()> data{{{chicken, 2, "cluck"},
                                                 {dog, 4, "woof"},
                                                 {cat, 4, "meow"},
                                                 {elephant, 4, "pawoo"},
                                                 {duck, 2, "quack"},
                                                 {snake, 0, "hissss"}}};
static_assert(data.size() == max_animal);

std::string_view getAnimalName(Animal::Type type) { return animals[type]; }
} // namespace Animal

std::optional<Animal::Type> getUserInput() {
  std::string name{};
  std::cout << "Enter an animal: ";
  std::getline(std::cin, name);
  for (std::size_t index{}; index < Animal::animals.size(); ++index) {
    if (Animal::animals[index] == name) {
      return static_cast<Animal::Type>(index);
    }
  }
  return std::nullopt;
}

std::ostream &operator<<(std::ostream &out, Animal::Type animal) {
  return out << getAnimalName(animal);
}

void printAnimal(const Animal::Data &animal) {
  std::cout << "A " << animal.name << " has " << animal.legs
            << " legs and says " << animal.sound << ".\n";
}

int main() {
  std::optional<Animal::Type> input{getUserInput()};

  if (!input) {
    std::cout << "That aninmal couldn't be found.\n";
  } else {
    printAnimal(Animal::data[*input]);
  }
}
}

std::cout << '\n';
std::cout << "Here is the data for the rest of the animals:\n";

for (const auto &animal : Animal::data) {
  if (animal.name != input) {
    printAnimal(animal);
  }
}

return 0;
}
