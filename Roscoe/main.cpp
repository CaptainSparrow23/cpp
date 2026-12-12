#include "Random.h"
#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <string_view>

namespace Potion {
enum Type { healing, mana, speed, invisibility, max_potions };

constexpr std::array types{healing, mana, speed, invisibility};
constexpr std::array costs{20, 30, 12, 50};
using namespace std::string_view_literals;
constexpr std::array names{"healing"sv, "mana"sv, "speed"sv, "invisibility"sv};

static_assert(std::size(types) == max_potions);
static_assert(std::size(costs) == max_potions);
static_assert(std::size(names) == max_potions);

} // namespace Potion

using Inventory = std::array<int, Potion::max_potions>;

class Player {

public:
  Player(std::string_view name) : m_name{name}, m_gold{Random::get(80, 120)} {}

  std::string_view getName() const { return m_name; }

  int getGold() const { return m_gold; }
  int &getGold() { return m_gold; }

  const Inventory &getInventory() const { return m_potionInventory; }
  Inventory &getInventory() { return m_potionInventory; }

private:
  std::string m_name{};
  Inventory m_potionInventory{};
  int m_gold{};
};

void shop() {
  std::cout << "Here is our selection for today:\n";
  for (auto type : Potion::types) {
    std::cout << static_cast<int>(type) << ") " << Potion::names[type]
              << " costs " << Potion::costs[type] << std::endl;
  }
};

void ignoreLine() {
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool clearFailedExtract() {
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

std::string getUserName() {
  std::cout << "Welcome to Roscoe's potion emporium!\n";
  while (true) {
    std::cout << "Enter your name: ";
    std::string name{};
    std::cin >> name;
    if (!clearFailedExtract()) {
      std::cout << "Invalid input\n";
      continue;
    }
    return name;
  }
}

std::optional<Potion::Type> getUserPotion() {
  char input{};
  while (true) {
    std::cout << "Enter the number of the potion you'd like to buy, or 'q' "
                 "to quit: ";
    std::cin >> input;
    ignoreLine();
    if (clearFailedExtract()) {
      std::cout << "That is an invalid input. Try again\n";
      continue;
    }
    if (input == 'q') {
      return std::nullopt;
    }
    int type = input - '0';
    if (type < 0 || type >= Potion::max_potions) {
      std::cout << "That is an invalid input. Try again\n";
      continue;
    }
    return static_cast<Potion::Type>(type);
  }
}
void quit(const Player &player) {
  std::cout << "Your inventory contains:\n";
  for (std::size_t i{}; i < std::size(player.getInventory()); ++i) {
    std::cout << player.getInventory()[i] << "x potion of " << Potion::names[i]
              << '\n';
  }
  std::cout << "You escaped with " << player.getGold() << " gold remaining.\n";
  std::cout << "\n";
  std::cout << "Thanks for shopping at Roscoe's potion emporium!\n";
};
int main() {
  Player player{getUserName()};
  std::cout << "Hello, " << player.getName() << ", you have "
            << player.getGold() << " gold.\n";
  std::cout << '\n';

  while (true) {
    shop();
    std::optional<Potion::Type> userInput{getUserPotion()};
    if (!userInput) {
      quit(player);
      break;
    }
    if (player.getGold() < Potion::costs[*userInput]) {
      std::cout << "You cannot afford that.\n";
      std::cout << '\n';
      continue;
    }
    player.getInventory()[*userInput] += 1;
    player.getGold() -= Potion::costs[*userInput];
    std::cout << "You purchased a potion of " << Potion::names[*userInput]
              << ". ";
    std::cout << "You have " << player.getGold() << " gold left.\n";
    std::cout << '\n';
  }
  return 0;
}
