#include <iostream>

enum class Animals
{
    pig,
    chicken,
    goat,
    cat,
    dog,
    duck
};

constexpr std::string_view getAnimalName(Animals animal)
{
    using enum Animals;
    switch (animal)
    {
    case pig:       return "pig";
    case chicken:   return "chiken";
    case goat:      return "goat";
    case cat:       return "cat";
    case dog:       return "dog";
    case duck:      return "duck";
    default:        return "???";
    }
}

std::ostream& operator<<(std::ostream& out, Animals animal)
{
    out << getAnimalName(animal);
    
    return out;
}

void printNumberOfLegs(Animals animal)
{
    using enum Animals;
    int legs{};
    switch (animal)
    {
    case pig:       {legs = 4; break;}
    case chicken:   {legs = 2; break;}
    case goat:      {legs = 4; break;}
    case cat:       {legs = 4; break;}
    case dog:       {legs = 4; break;}
    case duck:      {legs = 2; break;}
    default:        break;;
    };
    std::cout << "a " << animal << " has " << legs << " legs." << std::endl;
}
int main()
{
    printNumberOfLegs(Animals::cat);
    printNumberOfLegs(Animals::chicken);
    
    return 0;
}