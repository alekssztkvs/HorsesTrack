#include "Track.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    float length = 0.0f;
    int total = 0;
    const int horse_max = 7;

    std::cout << "Enter distance (1000 min - 10000 max):";
    std::cin >> length;
    std::cout << "Enter horses(from 1 to 7):";
    std::cin >> total;

    if (length < 1000.0f || length > 10000.0f)
    {
        length = 1000.0f;
    }
    if (total < 1)
    {
        total = 1;
    }
    total = (total > horse_max) ? horse_max : total;

    Track theTrack(length, total);
    theTrack.run();

    return 0;
}