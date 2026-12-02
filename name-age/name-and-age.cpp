#include <iostream>
#include <string>

int getNameLength();
int getAge();

int main()
{
    // Ask user for name length
    int nameLength{getNameLength()};

    // Ask user for age
    int age{getAge()};

    // Output sentence
    std::cout << "Your age + length of name is: " << age + nameLength << std::endl;

    return 0;
}

int getAge()
{
    std::cout << "Enter your age: ";
    int age{};
    std::cin >> age;
    return age;
}

int getNameLength()
{
    std::cout << "Enter you full name: ";
    std::string name{};
    std::getline(std::cin >> std::ws, name);
    int length{static_cast<int>(std::ssize(name))};
    return length;
}
