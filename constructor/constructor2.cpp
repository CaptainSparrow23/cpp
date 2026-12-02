#include <iostream>
#include <string>

class Ball {
private:
  static constexpr std::string_view default_colour{"black"};
  static constexpr double default_radius{10.0};
  std::string m_colour{default_colour};
  double m_radius{default_radius};

public:
  Ball(std::string_view colour = default_colour, double radius = default_radius)
      : m_colour{colour}, m_radius{radius} {
    std::cout << "Ball(" << m_colour << ", " << m_radius << ")\n";
  }

  Ball(double radius) : Ball{default_colour, radius} {}
};

int main() {
  Ball def{};
  Ball blue{"blue"};
  Ball twenty{20.0};
  Ball blueTwenty{"blue", 20.0};

  return 0;
}
