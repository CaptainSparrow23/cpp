#include <cstring>
#include <iostream>

void printString(char arr[]) {
  auto length = strlen(arr);
  for (auto i {0}; i < length; ++i) {
    std::cout << arr[i];
  }
}

int main() {
  char string[]{"Hello, world!"};
  printString(string);

  return 0;
}
