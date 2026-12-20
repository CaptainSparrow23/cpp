#include <iostream>
#include <string>
#include <string_view>
#include <vector>

using namespace std;

struct StudentGrade {
  std::string name{};
  char grade{};
};

class GradeMap {
public:
  char &operator[](std::string name) {
    auto found =
        std::find_if(m_map.begin(), m_map.end(),
                     [&](const auto &v) -> bool { return v.name == name; });
    if (found != m_map.end()) {
      return (*found).grade;
    } else {
      m_map.push_back(StudentGrade{name, ' '});
      return m_map.back().grade;
    }
  }

private:
  std::vector<StudentGrade> m_map{};
};

int main() {
  GradeMap grades{};

  grades["Joe"] = 'A';
  grades["Frank"] = 'B';

  std::cout << "Joe has a grade of " << grades["Joe"] << '\n';
  std::cout << "Frank has a grade of " << grades["Frank"] << '\n';

  return 0;
}
