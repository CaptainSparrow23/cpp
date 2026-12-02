#include <iostream>

int main()
{
    std::cout << "Enter an interger: ";
    int smaller {};
    std::cin >> smaller;
    std::cout << "Enter a larger integer: ";
    int larger {};
    std::cin >> larger;
   
   if (larger < smaller)
   {
       std::cout << "Swapping the values" << std::endl;
       int tmp = larger;
       larger = smaller;
       smaller = tmp;
   };

   std::cout << "The smaller value is " << smaller << std::endl;
   std::cout << "The larger value is " << larger << std::endl;
   
   return 0;
   
}