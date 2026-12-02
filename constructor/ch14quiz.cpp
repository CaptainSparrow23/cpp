#include <iostream>

class Point2d {
public:
  Point2d() = default;
  Point2d(double x, double y) : m_x{x}, m_y{y} {}
  double getX() const { return m_x; }
  double getY() const { return m_y; }
  void print() const {
    std::cout << "Point2d(" << getX() << ", " << getY() << ")\n";
  }
  double distanceTo(const Point2d &point) const {   
    return std::sqrt((m_x - point.m_x) * (m_x - point.m_x) +
                     (m_y - point.m_y) * (m_y - point.m_y));
  }

private:
  double m_x{};
  double m_y{};
};

int main() {
  Point2d first{};
  Point2d second{3.0, 4.0};

  // Point2d third{4.0}

  first.print();
  second.print();

  std::cout << "Distance between two points: " << first.distanceTo(second)
            << "\n";

  return 0;
}
