#include <bitset>
#include <cstdint>
#include <iostream>

int main()
{
    [[maybe_unused]] constexpr std::uint8_t option_viewed { 0x01 };     // 0b0000'0001
    [[maybe_unused]] constexpr std::uint8_t option_edited { 0x02 };     // 0b0000'0010
    [[maybe_unused]] constexpr std::uint8_t option_favourited { 0x04 }; // 0b0000'0100
    [[maybe_unused]] constexpr std::uint8_t option_shared { 0x08 };     // 0b0000'1000
    [[maybe_unused]] constexpr std::uint8_t option_deleted { 0x10 };    // 0b0001'0000

    std::uint8_t myArticleFlags { option_favourited };

    myArticleFlags |= option_viewed; 

    std::cout << std::bitset<8>{ myArticleFlags } << std::endl;

    return 0;

    
}