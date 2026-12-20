#include <cassert>
#include <iostream>
#include <string>
#include <string_view>

class MyString {
public:
  explicit MyString(std::string string) : m_string{string} {};

  friend std::ostream &operator<<(std::ostream &out, const auto &a) {
    out << a.m_string;
    return out;
  }

  std::string_view operator()(std::size_t start, std::size_t length) const {
    assert(start + length <= m_string.length() - 1 && "substring out of range");
    return std::string_view{m_string.substr(start, length)};
  }

private:
  std::string m_string{};
};

int main() {
  MyString s{"Hello, world!"};
  std::cout << s(7, 5) << '\n'; // start at index 7 and return 5 characters

  return 0;
}
