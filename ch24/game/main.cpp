#include "Random.h"
#include <array>
#include <cassert>
#include <iostream>
#include <string>
#include <string_view>

class Creature {
protected:
  std::string m_name{};
  char m_symbol{};
  int m_health{};
  int m_dmg{};
  int m_gold{};

public:
  Creature(std::string_view name, char symbol, int health, int dmg, int gold)
      : m_name{name}, m_symbol{symbol}, m_health{health}, m_dmg{dmg},
        m_gold{gold} {}

  std::string_view getName() const { return m_name; }
  char getSymbol() const { return m_symbol; }
  int getHealth() const { return m_health; }
  int getDamage() const { return m_dmg; }
  int getGold() const { return m_gold; }

  void reduceHealth(int i) {
    assert(i >= 0 && "Damage cannot be negative");
    m_health -= i;
  }

  bool isDead() const { return m_health <= 0; }

  void addGold(int i) {
    assert(i >= 0 && "Gold being added cannot be negative");
    m_gold += i;
  }
};

class Monster;

class Player : public Creature {
private:
  int m_level{1};

public:
  enum Action { fight, escapeSuccess, escapeFail };
  Player(std::string_view name) : Creature{name, '@', 10, 1, 0} {}
  int getLevel() const { return m_level; }
  bool hasWon() const { return m_level >= 20; }
  void levelUp() {
    m_level += 1;
    m_dmg += 1;
  }
  Action fightMonster() const {
    while (true) {
      char input{};
      std::cout << "(R)un or (F)ight: ";
      std::cin >> input;

      if (input == 'f')
        return fight;
      if (input == 'r') {
        int chance{Random::get(1, 100)};
        if (chance > 50) {
          return escapeSuccess;
        } else {
          return escapeFail;
        }
      }
    }
  }

  void attackMonster(Monster &monster);
};

class Monster : public Creature {
public:
  enum Type { dragon, orc, slime, max_type };

private:
  static inline const std::array<Creature, static_cast<size_t>(max_type)>
      monsterData{{{"dragon", 'D', 20, 4, 100},
                   {"orc", 'o', 4, 2, 25},
                   {"slime", 's', 1, 1, 10}}};
  static_assert(std::size(monsterData) == max_type);

public:
  Monster(Type type) : Creature{monsterData[type]} {}

  static Monster getRandomMonster() {
    int rand{Random::get(0, max_type - 1)};
    return Monster(static_cast<Type>(rand));
  }

  void attackPlayer(Player &player);
};

void Player::attackMonster(Monster &monster) {
  assert(!monster.isDead() && "Monster already dead");
  monster.reduceHealth(m_dmg);
  std::cout << "You hit the " << monster.getName() << " for " << m_dmg
            << " damage.\n";
}
void Monster::attackPlayer(Player &player) {
  assert(!player.isDead() && "Player already dead");
  player.reduceHealth(m_dmg);
  std::cout << "The " << m_name << " hit you for " << m_dmg << " damage.\n";
}

int main() {
  std::cout << "Enter your name: ";
  std::string name;
  std::cin >> name;

  Player player{name};
  std::cout << "Welcome, " << player.getName() << '\n';

  while (!player.hasWon() && !player.isDead()) {
    Monster monster{Monster::getRandomMonster()};
    std::cout << "You have encountered a " << monster.getName() << " ("
              << monster.getSymbol() << ")\n";

    while (!monster.isDead() && !player.isDead()) {
      using enum Player::Action;
      Player::Action action{player.fightMonster()};

      if (action == escapeSuccess) {
        // successfull escape
        std::cout << "You successfully fled.\n";
        break;
      }
      if (action == escapeFail) {
        std::cout << "You failed to flee.\n";
      }

      if (action == fight) {
        // player attack moneter
        player.attackMonster(monster);
      }
      if (!monster.isDead())
        monster.attackPlayer(player);
    }
    if (monster.isDead()) {
      std::cout << "You killed the " << monster.getName() << ".\n";
      player.levelUp();
      player.addGold(monster.getGold());
      std::cout << "You are now level " << player.getLevel() << '\n';
      std::cout << "You found " << monster.getGold() << " gold.\n";
    }
  }
  if (player.hasWon()) {
    std::cout << "You hit level 20 and won with " << player.getGold()
              << " gold\n";
    std::cout << "Perhaps you might yet shake the stars.\n";
  }
  if (player.isDead()) {
    std::cout << "You died at level " << player.getLevel() << " and with "
              << player.getGold() << " gold.\n";
    std::cout << "Too bad you can't take it with you!\n";
    return 0;
  }
  return 0;
}
