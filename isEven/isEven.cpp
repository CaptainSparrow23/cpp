#include <iostream>
#include <string_view>

std::string getApplespluralized(int quantity)
{
    return (quantity == 1) ? "apple" : "apples";
}

std::string_view getQuantityPhrase(int quantity)
{
    if (quantity < 0)
    {
        return "negative";
    }
    else if (quantity == 1)
    {
        return "a single";
    }
    else if (quantity == 2)
    {
        return "a couple of";
    }
    else if (quantity == 3)
    {
        return "a few";
    }
    else
    {
        return "many";
    }
}

int main()
{
    constexpr int maryApples{3};
    std::cout << "Mary has " << getQuantityPhrase(maryApples) << " " << getApplespluralized(maryApples) << std::endl;

    std::cout << "How many apples do you have? ";
    int numApples{};
    std::cin >> numApples;

    std::cout << "You have " << getQuantityPhrase(numApples) << " " << getApplespluralized(numApples) << std::endl;

    return 0;
}
