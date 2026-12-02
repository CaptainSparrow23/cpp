#include <iostream>

double getValue();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);

int main()
{
    double x = {getValue()};
    double y = {getValue()};

    std::cout << "Enter +, -, *, or /: ";
    char op;
    std::cin >> op;

    if (op == '+')
    {
        std::cout << x << " + " << y << " is " << add(x, y) << std::endl;
    }
    else if (op == '-')
    {
        std::cout << x << " - " << y << " is " << subtract(x, y) << std::endl;
    }
    else if (op == '*')
    {
        std::cout << x << " * " << y << " is " << multiply(x, y) << std::endl;
    }
    else if (op == '/')
    {
        std::cout << x << " / " << y << " is " << divide(x, y) << std::endl;
    }
    else
    {
        std::cout << "Invalid operator!" << std::endl;
    }

    // switch (op)
    // {
    //     case '+':
    //         std::cout << x << " + " << y << " = " << add(x, y) << std::endl;
    //         break;
    //     case '-':
    //         std::cout << x << " - " << y << " = " << subtract(x, y) << std::endl;
    //         break;
    //     case '*':
    //         std::cout << x << " * " << y << " = " << multiply(x, y) << std::endl;
    //         break;
    //     case '/':
    //         std::cout << x << " / " << y << " = " << divide(x, y) << std::endl;
    //         break;
    //     default:
    //         std::cout << "Invalid operator!" << std::endl;
    // }

    return 0;
}

double getValue()
{
    std::cout << "Enter a double value: ";
    double value;
    std::cin >> value;
    return value;
}

double add(double a, double b)
{
    return a + b;
}

double subtract(double a, double b)
{
    return a - b;
}

double multiply(double a, double b)
{
    return a * b;
}

double divide(double a, double b)
{
    return a / b;
}
