#include <iostream>

class Average {
public:
  int getNum() { return m_num; }

  std::int32_t getAvg() { return m_sum; }

  Average &operator+=(int x) {
    m_sum += x;
    m_num += 1;
    return *this;
  }
  friend std::ostream &operator<<(std::ostream &out, const Average &a);

private:
  std::int32_t m_sum{};
  int m_num{};
};

std::ostream &operator<<(std::ostream &out, const Average &a) {
  if (a.m_num == 0) {
    out << 0;
    return out;
  }
  double result{(double)a.m_sum / a.m_num};
  out << result;
  return out;
}
int main() {
  Average avg{};
  std::cout << avg << '\n';

  avg += 4;
  std::cout << avg << '\n'; // 4 / 1 = 4

  avg += 8;
  std::cout << avg << '\n'; // (4 + 8) / 2 = 6

  avg += 24;
  std::cout << avg << '\n'; // (4 + 8 + 24) / 3 = 12

  avg += -10;
  std::cout << avg << '\n'; // (4 + 8 + 24 - 10) / 4 = 6.5

  (avg += 6) += 10;         // 2 calls chained together
  std::cout << avg << '\n'; // (4 + 8 + 24 - 10 + 6 + 10) / 6 = 7

  Average copy{avg};
  std::cout << copy << '\n';

  return 0;
}
