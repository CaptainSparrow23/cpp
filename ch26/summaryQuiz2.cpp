#include <iostream>
#include <string>

template <typename T, typename U> class Pair {
private:
  T m_x{};
  U m_y{};
public:
  Pair(const T &x, const U &y) : m_x{x}, m_y{y} {}
  const T &first() const { return m_x; }
  const U &second() const { return m_y; }
  T &first() { return m_x; }
  U &second() { return m_y; }
};

template <typename U> class StringValuePair : public Pair<std::string, U> {
public:
  using Pair<std::string, U>::Pair;
};

int main() {
  StringValuePair<int> svp{"Hello", 5};
  std::cout << "Pair: " << svp.first() << ' ' << svp.second() << '\n';

  return 0;
}
