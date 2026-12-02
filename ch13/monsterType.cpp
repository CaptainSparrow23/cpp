enum class MonsterType { orc, goblin, troll, ogre, skeleton };

int main() {
  [[maybe_unused]] MonsterType monster{MonsterType::skeleton};

  return 0;
}
