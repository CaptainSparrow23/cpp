#include <cassert>
#include <iostream>
#include <string_view>
#include <vector>

namespace Player {
enum Items { health_potion, torch, arrow, item_count };
};

void printTotalInventory(const std::vector<int> &inventory) {
  int total{};
  for (int i : inventory) {
    total += i;
  }
  std::cout << "You have " << total << " total items";
}

void printHealthPotion(const std::vector<int> &inventory) {
  int count{inventory[Player::health_potion]};
  std::cout << "You have " << count;
  if (count == 1) {
    std::cout << " health potion";
  } else {
    std::cout << " health potions";
  }
  std::cout << '\n';
}
void printTorches(const std::vector<int> &inventory) {
  int count{inventory[Player::torch]};
  std::cout << "You have " << count;
  if (count == 1) {
    std::cout << " torch";
  } else {
    std::cout << " torches";
  }
  std::cout << '\n';
}
void printArrows(const std::vector<int> &inventory) {
  int count{inventory[Player::arrow]};
  std::cout << "You have " << count;
  if (count == 1) {
    std::cout << " arrow";
  } else {
    std::cout << " arrows";
  }
  std::cout << '\n';
}

int main() {
  // question 1
  std::vector v1{2, 4, 6, 8, 10, 12};
  const std::vector v2{1.2, 3.4, 5.6, 7.8};
  const std::vector<std::string_view> v3{"Alex", "Brad", "Charles", "Dave"};
  std::vector v4{12};
  std::vector<int> v5(12);

  // question 2
  std::vector<int> inventory{1, 5, 10};

  assert(inventory.size() == Player::item_count);

  printHealthPotion(inventory);
  printTorches(inventory);
  printArrows(inventory);
  printTotalInventory(inventory);

  return 0;
}
