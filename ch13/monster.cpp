#include <iostream>
#include <string>
#include <string_view>

enum class MonsterType { orge, dragon, orc, giantSpider, slime };

constexpr std::string_view getMonsterType(MonsterType type) {
  using enum MonsterType;

  switch (type) {
  case orge:
    return "Orge";
  case dragon:
    return "Dragon";
  case orc:
    return "Orc";
  case giantSpider:
    return "Giant Spider";
  case slime:
    return "Slime";
  default:
    return "???";
  }
}

std::ostream &operator<<(std::ostream &out, MonsterType type) {
  out << getMonsterType(type);
  return out;
}

struct Monster {
  MonsterType type;
  std::string name;
  int health = 0;
};

void printMonster(const Monster& monster) {
  std::cout << "This " << monster.type << " is named " << monster.name
            << " and has " << monster.health << " health.\n";
}

int main() {
  using enum MonsterType;

  Monster monster1{.type = orge, .name = "Torg", .health = 145};
  Monster monster2{.type = slime, .name = "Blurp", .health = 23};

  printMonster(monster1);
  printMonster(monster2);

  return 0;
}
