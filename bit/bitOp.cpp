#include <bitset>
#include <iostream>

// rotate
std::bitset<4> rotl(std::bitset<4> bits)
{   
    bits >>= 3;
    
    return static_cast<std::bitset<4>>(bits);
};

int main() 
{
    std::bitset<4> bits1 { 0b0001 };
    std::cout << rotl(bits1) << std::endl;

    std::bitset<4> bits2 { 0b1001 };
    std::cout << rotl(bits2) << std::endl;

    return 0;
};
