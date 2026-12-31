#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>

class Shape {
private:
  virtual std::ostream &print(std::ostream &out) const = 0;

public:
  friend std::ostream &operator<<(std::ostream &out, const Shape &shape) {
    return shape.print(out);
  }

  virtual ~Shape() = default;
};

class Point {
private:
  int m_x{};
  int m_y{};

public:
  explicit Point(int x = 0, int y = 0) : m_x{x}, m_y{y} {}

  friend std::ostream &operator<<(std::ostream &out, const Point &p) {
    return out << "Point(" << p.m_x << ", " << p.m_y << ')';
  }
};

class Triangle : public Shape {
private:
  Point m_1{};
  Point m_2{};
  Point m_3{};

public:
  Triangle(Point one, Point two, Point three)
      : m_1{one}, m_2{two}, m_3{three} {}

  std::ostream &print(std::ostream &out) const override {
    return out << "Triangle(" << m_1 << ", " << m_2 << ", " << m_3 << ")";
  }
};

class Circle : public Shape {
private:
  Point m_center;
  int m_radius{};

public:
  Circle(Point center, int radius) : m_center{center}, m_radius{radius} {}

  std::ostream &print(std::ostream &out) const override {
    return out << "Circle(" << m_center << ", radius " << m_radius << ")";
  }

  int getRadius() const { return m_radius; }
};

int getLargestRadius(const std::vector<std::unique_ptr<Shape>> &v);

int main() {
  std::vector<std::unique_ptr<Shape>> v{};
  v.push_back(std::make_unique<Circle>(Point{1, 2}, 7));
  v.push_back(
      std::make_unique<Triangle>(Point{1, 2}, Point{3, 4}, Point{5, 6}));
  v.push_back(std::make_unique<Circle>(Point{7, 8}, 3));

  // print each shape in vector v on its own line here
  for (const auto &ref : v) {
    std::cout << *ref << '\n';
  }

  std::cout << "The largest radius is: " << getLargestRadius(v)
            << '\n'; // write this function

  // delete each element in the vector here
  return 0;
}

int getLargestRadius(const std::vector<std::unique_ptr<Shape>> &v) {
  int max_radius{};
  for (auto &ref : v) {
    if (auto *c{dynamic_cast<const Circle *>(ref.get())})
      max_radius = std::max(max_radius, c->getRadius());
  }
  return max_radius;
}
