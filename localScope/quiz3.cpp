#include <iostream>

int accumulate(int x);

int main()
{
    std::cout << accumulate(4) << std::endl;
    std::cout << accumulate(3) << std::endl;
    std::cout << accumulate(2) << std::endl;
    std::cout << accumulate(1) << std::endl;

    return 0;
}

int accumulate(int x)
{
    static int value {};
    value += x;
    return value;
}
