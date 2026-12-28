#include "Random.h"
#include <array>
#include <iostream>
#include <limits>

using namespace std;

constexpr int g_consoleLines{25};
// board
// display the board
// display tiles
// initialise random state
// slide tiles
// check win condition
//

class Tile {
public:
  explicit Tile(int x = 0) : m_value{x} {}
  friend ostream &operator<<(ostream &out, const Tile &tile) {
    if (tile.getNum() > 9) // if two digit number
      out << " " << tile.getNum() << " ";
    else if (tile.getNum() > 0) // if one digit number
      out << "  " << tile.getNum() << " ";
    else if (tile.getNum() == 0) // if empty spot
      out << "    ";
    return out;
  }
  int getNum() const { return m_value; }

  bool isEmpty() const { return !m_value; }

private:
  int m_value{};
};

class Direction {
public:
  enum Type { up, down, left, right };
  Direction(Type t = up) : m_direction{t} {}

  Direction::Type getDirection() { return m_direction; }

  friend ostream &operator<<(ostream &out, const Direction &d) {
    switch (d.m_direction) {
    case up:
      out << "up";
      break;
    case down:
      out << "down";
      break;
    case left:
      out << "left";
      break;
    case right:
      out << "right";
      break;
    }
    return out;
  }

  Direction operator-() const {
    switch (m_direction) {
    case up:
      return Direction{down};
    case down:
      return Direction{up};
    case left:
      return Direction{right};
    case right:
      return Direction{left};
    }
  }

private:
  Type m_direction{};
};

Direction getRandomDirection() {
  int rand{Random::get(0, 3)};
  return Direction{static_cast<Direction::Type>(rand)};
}

class Point {
public:
  Point(int x = 0, int y = 0) : m_x{x}, m_y{y} {};
  friend bool operator==(const Point &a, const Point &b) {
    return a.m_x == b.m_x && a.m_y == b.m_y;
  }
  friend bool operator!=(const Point &a, const Point &b) { return !(a == b); }
  Point getAdjacentPoint(Direction d) {
    using enum Direction::Type;
    switch (d.getDirection()) {
    case up:
      return Point(m_x, m_y - 1);
    case down:
      return Point(m_x, m_y + 1);
    case left:
      return Point(m_x - 1, m_y);
    case right:
      return Point(m_x + 1, m_y);
    }
  }

  size_t getX() { return static_cast<size_t>(m_x); }
  size_t getY() { return static_cast<size_t>(m_y); }

private:
  int m_x{};
  int m_y{};
};

class Board {
public:
  Board() = default;
  friend ostream &operator<<(ostream &out, const Board &board) {
    for (int i{}; i < g_consoleLines; ++i)
      out << '\n';
    for (const auto &row : board.m_tiles) {
      for (const auto &tile : row)
        out << tile;
      out << '\n';
    }
    return out;
  }
  friend bool operator==(const Board &a, const Board &b) {
    for (size_t r{}; r < s_size; ++r) {
      for (size_t c{}; c < s_size; ++c) {
        if (a.m_tiles[r][c].getNum() != b.m_tiles[r][c].getNum()) {
          return false;
        }
      }
    }
    return true;
  }
  friend bool operator!=(const Board &a, const Board &b) { return !(a == b); }

  bool moveTile(Direction d) {
    Direction opposite{-d};
    Point empty{};
    for (size_t r{}; r < s_size; ++r) {
      for (size_t c{}; c < s_size; ++c) {
        if (m_tiles[r][c].getNum() == 0) {
          empty = Point{static_cast<int>(c), static_cast<int>(r)};
        }
      }
    }
    Point adj(empty.getAdjacentPoint(opposite));
    if (int(adj.getX()) >= 4 || int(adj.getX()) < 0 || int(adj.getY()) >= 4 ||
        int(adj.getY()) < 0)
      return false;
    swap(m_tiles[empty.getY()][empty.getX()], m_tiles[adj.getY()][adj.getX()]);
    return true;
  }

private:
  static constexpr int s_size{4};

  using Row = std::array<Tile, s_size>;

  std::array<Row, s_size> m_tiles{Row{Tile{1}, Tile{2}, Tile{3}, Tile{4}},
                                  Row{Tile{5}, Tile{6}, Tile{7}, Tile{8}},
                                  Row{Tile{9}, Tile{10}, Tile{11}, Tile{12}},
                                  Row{Tile{13}, Tile{14}, Tile{15}, Tile{0}}};
};

Board generateRandomBoard() {
  Board b{};
  do {
    int rounds{Random::get(50, 100)};

    for (int i{}; i < rounds; ++i) {
      b.moveTile(getRandomDirection());
    }
  } while (b == Board{});

  return b;
}

namespace UserInput {
bool isValidCommand(char ch) {
  return ch == 'w' || ch == 'a' || ch == 's' || ch == 'd' || ch == 'q';
}
void ignoreLine() { cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
bool clearFailedExtraction() {
  if (!cin) {
    if (cin.eof()) {
      exit(0);
    }
    if (cin.bad()) {
      exit(1);
    }
    cin.clear();
    ignoreLine();
    return true;
  }
  return false;
}
char getInput() {
  while (true) {
    char ch;
    cin >> ch;
    if (clearFailedExtraction()) {
      continue;
    }
    ignoreLine();
    return ch;
  };
}
Direction charToDirection(char ch) {
  switch (ch) {
  case 'w':
    return Direction{Direction::up};
  case 'a':
    return Direction{Direction::left};
  case 's':
    return Direction{Direction::down};
  case 'd':
    return Direction{Direction::right};
  default:
    break;
  }
  cout << "Invalid direction";
  return Direction{Direction::up};
}
} // namespace UserInput

int main() {
  Board board{};
  Board random = generateRandomBoard();
  std::cout << random;

  std::cout << "Enter a command: ";
  while (board != random) {
    char ch{UserInput::getInput()};
    if (ch == 'q') {
      std::cout << "\n\nBye!\n\n";
      return 0;
    }
    Direction dir{UserInput::charToDirection(ch)};

    if (!UserInput::isValidCommand(ch))
      continue;

    bool userMoved{random.moveTile(dir)};
    if (userMoved)
      std::cout << random;
  }
  cout << "\n\nYou won!\n\n";
  return 0;
}
