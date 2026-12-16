#include "Horse.h"
#include "Track.h"

#include <cstdlib>
#include <iostream>


bool ComHorse::horse_tick(Horse* const hArr[], int count)
{
    const int accel = 4;
    for (int i = 0; i < count; i++)
    {
        if (this->get_distance() - hArr[i]->get_distance() < 30)
        {
            this->accelerate(accel);
            break;
        }
    }
    return true;
}

void Horse::display_horse()
{
    int track = static_cast<int>(ptrTrack->get_track_len());
    int flatdist = static_cast<int>(distance_run);
    int step = track /100;
    bool drawn = false;

    for (int i = 0; i < track; i += step)
    {
        if (i + step >= flatdist && i - step <= flatdist && !drawn)
        {
            std::cout << horse_number;
            drawn = true;
        }
        else
        {
            std::cout << "-";
        }
    }
    std::cout << std::endl;
}

//Randomly move horse
void Horse::moveHorse(float elapsedTime)
{
    const int speed_range = 50;
    const float r = static_cast<float>(std::rand() % speed_range) / speed_range;
    const float trackLen = ptrTrack->get_track_len();

    distance_run += static_cast<float>((std::rand() % speed_range) + 1) - r;
    if (distance_run > trackLen)
    {
        distance_run = trackLen;
    }
    finish_time = elapsedTime;
}

// Randomly increase distance_run
void Horse::accelerate(int max)
{
    const int r = (std::rand() % max) + 1;
    distance_run += r;
    if (distance_run >= ptrTrack->get_track_len())
    {
        distance_run = ptrTrack->get_track_len();
    }
}
