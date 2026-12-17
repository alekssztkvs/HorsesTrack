#include "Safeinput.h"
#include <iostream>


float SafeInput::safeFloatInput()
{
    float i;
    std::cin.unsetf(std::ios::skipws);
    while (true)
    {
        std::cin >> i;
        if (std::cin.good())
        {
            break;
        }
        std::cin.clear();
        std::cout << "Incorrect data, enter floating number\n";
        std::cin.ignore(SafeInput::max, '\n');

    }
    return i;
}

int SafeInput::safeIntInput()
{
    int i;
    std::cin.unsetf(std::ios::skipws);
    while (true)
    {
        std::cin >> i;
        if (std::cin.good())
        {
            break;
        }
        std::cin.clear();
        std::cout << "Incorrect data, enter an integer\n";
        std::cin.ignore(SafeInput::max, '\n');

    }
    return i;
}