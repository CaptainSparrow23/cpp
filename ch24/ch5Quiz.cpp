#include <iostream>
#include <string>

class Fruit {
private:
  std::string m_name{};
  std::string m_colour{};

public:
  Fruit(std::string name, std::string colour)
      : m_name{name}, m_colour{colour} {}
  std::string_view getName() const { return m_name; }
  std::string_view getColour() const { return m_colour; }
};

class Apple : public Fruit {
private:
  double m_fibre{};

public:
  Apple(std::string name, std::string colour, double fibre)
      : Fruit{name, colour}, m_fibre{fibre} {}

  friend std::ostream &operator<<(std::ostream &out, const Apple &apple) {
    out << "Apple(" << apple.getName() << ", " << apple.getColour() << ", "
        << apple.m_fibre << ")";
    return out;
  }
};

class Banana : public Fruit {
public:
  Banana(std::string name, std::string colour) : Fruit{name, colour} {};

  friend std::ostream &operator<<(std::ostream &out, const Banana &banana) {
    out << "Apple(" << banana.getName() << ", " << banana.getColour() << ")";
    return out;
  }
};

int main() {
  const Apple a{"Red delicious", "red", 4.2};
  std::cout << a << '\n';

  const Banana b{"Cavendish", "yellow"};
  std::cout << b << '\n';

  return 0;
}
