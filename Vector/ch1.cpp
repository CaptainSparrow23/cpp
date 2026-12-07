#include <iostream>
#include <vector>

int main() {
  std::vector v{1, 4, 9, 16, 25};

  std::vector<double> temperature(365);

  std::vector<int> input(3);

  std::cout << "Enter 3 integers: ";
  std::cin >> input[0];
  std::cin >> input[1];
  std::cin >> input[2];

  std::cout << "The sum is: " << input[0] + input[1] + soinput[2] << std::endl;
  std::cout << "The product is: " << input[0] * input[1] * input[2] << std::endl;
  
  

  return 0;
}
