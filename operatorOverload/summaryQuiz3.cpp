#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>

class IntArray {
public:
  explicit IntArray(std::size_t n) : m_length{n} {
    assert(n > 0 && "Array length must be greater than 0");
    m_array = new int[n]{};
  }

  IntArray(const IntArray &other) : IntArray{other.m_length} {
    for (auto i{0uz}; i < other.m_length; ++i) {
      m_array[i] = other[i];
    }
  }; // copy constructor
  IntArray &operator=(const IntArray &other) {
    if (this == &other) {
      return *this;
    }
    IntArray copy{other}; // reuse copy constructor written above

    std::swap(m_length, copy.m_length);
    std::swap(m_array, copy.m_array);
    return *this;
  } // copy assignment operator overload
  ~IntArray() { delete[] m_array; } // destructor
  friend std::ostream &operator<<(std::ostream &out, const IntArray &arr);

  const int &operator[](std::size_t n) const {
    assert(n < m_length);
    return m_array[n];
  };

  int &operator[](std::size_t n) {
    assert(n < m_length);
    return m_array[n];
  }

private:
  std::size_t m_length{};
  int *m_array{};
};

std::ostream &operator<<(std::ostream &out, const IntArray &arr) {
  for (auto i{0uz}; i < arr.m_length; ++i) {
    out << arr[i] << ' ';
  }
  return out;
}

IntArray fillArray() {
  IntArray a(5);

  a[0] = 5;
  a[1] = 8;
  a[2] = 2;
  a[3] = 3;
  a[4] = 6;

  return a;
}

int main() {
  IntArray a{fillArray()};

  std::cout << a << '\n';

  auto &ref{
      a}; // we're using this reference to avoid compiler self-assignment errors
  a = ref;

  IntArray b(1);
  b = a;

  a[4] = 7;

  std::cout << b << '\n';

  return 0;
}
