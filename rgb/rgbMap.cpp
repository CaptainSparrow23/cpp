#include <cstdint>
#include <iostream>

int main()
{
    constexpr std::uint32_t redBits { 0xFF000000 };     // red bitmask
    constexpr std::uint32_t greenBits { 0x00FF0000 };   // green bitmask
    constexpr std::uint32_t blueBits { 0x0000FF00 };    // blue bitmask
    constexpr std::uint32_t alphaBits { 0x0000FF00 };    // blue bitmask

    std::cout << "Enter a 32-bit RGBA colour vaue in hexedecimal: ";
    std::uint32_t pixel {};
    std::cin >> std::hex >> pixel; // std::hex allows us to read in a hex value

    const std::uint8_t red {static_cast<std::uint8_t>((pixel & redBits) >> 24)};
    const std::uint8_t green {static_cast<std::uint8_t>((pixel & greenBits) >> 16)};
    const std::uint8_t blue {static_cast<std::uint8_t>((pixel & blueBits) >> 8)};
    const std::uint8_t alpha {static_cast<std::uint8_t>(pixel & alphaBits)};


    std::cout << std::hex;
    std::cout << "The value you entered has red: " << static_cast<int>(red) << std::endl;
    std::cout << "The value you entered has green: " << static_cast<int>(green) << std::endl;
    std::cout << "The value you entered has blue: " << static_cast<int>(blue) << std::endl;
    std::cout << "The value you entered has alpha: " << static_cast<int>(alpha) << std::endl;
    
    return 0;
}