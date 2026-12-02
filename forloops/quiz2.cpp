#include <iostream>

int sumTo(int x);

int main()
{
    std::cout << "Enter a integer: ";
    int x {};
    std::cin >> x;
    std::cout << sumTo(x) << '\n';
    return 0;
}

int sumTo(int x)
{
    int total {};
    for (int i = 0; i <= x; ++i)
    {
        total += i;
    }
    return total;
}