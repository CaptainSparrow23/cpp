#include <iostream>

double getTowerHeight() {
  std::cout << "Enter the height of the tower in meters: ";
  double towerHeight{};
  std::cin >> towerHeight;
  return towerHeight;
}

double calculateBallHeight(double towerHeight, int seconds) {
  static const double gravity{9.8};
  const double fallDistance{gravity * (seconds * seconds) / 2.0};
  const double ballHeight{towerHeight - fallDistance};
  if (ballHeight < 0.0) {
    return 0.0;
  }
  
  return ballHeight;
}

void printBallHeight(double ballHeight, int seconds) {
  if (ballHeight > 0.0) {
    std::cout << "At " << seconds
              << " seconds, the ball is at height: " << ballHeight
              << " meters\n";
  } else {
    std::cout << "At " << seconds << " seconds, the ball is on the ground.\n";
  }
}

int main() {
  const double towerHeight{getTowerHeight()};

  int time{};
  double ballHeight = towerHeight;

  while (ballHeight > 0.0) {
    ballHeight = calculateBallHeight(towerHeight, time);
    printBallHeight(ballHeight, time++);
  }

  return 0;
}
