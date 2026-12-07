#include "Random.h"
#include <iostream>
#include <string>
#include <string_view>

class Monster {
public:
  enum Type {
    dragon,
    goblin,
    ogre,
    orc,
    skeleton,
    troll,
    vampire,
    zombie,
    maxMonsterTypes
  };
  Monster(Type type, std::string_view name, std::string_view roar,
          int hitPoints)
      : m_type{type}, m_name{name}, m_roar{roar}, m_hitPoints{hitPoints} {};

  constexpr std::string_view getMonsterType(Monster::Type type) const {
    switch (type) {
    case dragon:
      return "dragon";
    case goblin:
      return "goblin";
    case ogre:
      return "ogre";
    case orc:
      return "orc";
    case skeleton:
      return "skeleton";
    case troll:
      return "troll";
    case vampire:
      return "vampire";
    case zombie:
      return "zombie";
    default:
      return "???";
    }
  }

  void print() const {
    std::cout << m_name << " the " << getMonsterType(m_type);
    if (m_hitPoints > 0) {
      std::cout << " has " << m_hitPoints << " hit points and says " << m_roar
                << ".\n";
    } else {
      std::cout << " is dead.";
    }
  }

private:
  Type m_type{};
  std::string m_name{};
  std::string m_roar{};
  int m_hitPoints{};
};

namespace MonsterGenerator {

std::string_view getName(int x) {
  switch (x) {
  case 0:
    return "Blarg";
  case 1:
    return "Yena";
  case 2:
    return "Bobby";
  case 3:
    return "Adam";
  case 4:
    return "Charles";
  case 5:
    return "Javi";
  default:
    return "???";
  }
}
std::string_view getRoar(int x) {
  switch (x) {
  case 0:
    return "*ROAR*";
  case 1:
    return "*SIKE*";
  case 2:
    return "*YOLO*";
  case 3:
    return "*BITCH*";
  case 4:
    return "*BITCH*";
  case 5:
    return "*BRUH*";
  default:
    return "???";
  }
}
Monster generate() {
  return Monster{Monster::skeleton, getName(Random::get(0, 5)),
                 getRoar(Random::get(0, 5)), Random::get(0, 100)};
};
} // namespace MonsterGenerator

int main() {
  Monster m{MonsterGenerator::generate()};
  m.print();

  return 0;
}
