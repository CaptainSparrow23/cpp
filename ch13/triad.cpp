#include <iostream>

template<typename T>
struct Triad
{
    T one{};
    T two{};
    T three{};
};

template<typename U>
void print(const Triad<U>& triad)
{
    std::cout << '[' << triad.one <<',' << triad.two << ',' << triad.three << ']';
}

int main()
{
    Triad one {1,2,3};
    Triad two {1.2,3.4,5.6};

    print(one);
    print(two);
    return 0;
}