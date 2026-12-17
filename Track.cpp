#include "Track.h"
#include "Horse.h"
#include "Safeinput.h"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <iostream>
#include <random>
#include <thread>
#include <vector>

float Track::get_track_len() const
{
    return track_length;
}

// Simulate track run
void Track::run()
{
    bool winner = false;
    //int winner_idx = 0;
    int win_count = 0;
    float distance = 0.0f;
    float half_track = track_length / 2.0f;
    int leading_idx = 0;
    bool hasLeader = false;

    int* horses_turns = new int[horse_count];
    for (int i = 0; i < horse_count; i++)
    {
        horses_turns[i] = i;
    }

    while (!winner)
    {
        std::shuffle(horses_turns, horses_turns + horse_count, std::default_random_engine(time(0)));
        elapsed_time += 1.75f;

        for (int i = 0; i < horse_count; i++)
        {
            int idx = horses_turns[i];
            hArray[idx]->moveHorse(elapsed_time);

            if (hasLeader)
            {
                hArray[idx]->horse_tick(hArray, horse_count);
            }

            float horseCurrentDistance = hArray[idx]->get_distance();

            if (horseCurrentDistance > distance)
            {
                distance = horseCurrentDistance;
                leading_idx = idx;
            }

            if (distance >= half_track && !hasLeader)
            {
                Horse* upgraded = new ComHorse(*hArray[idx]);
                delete hArray[idx];
                hArray[idx] = upgraded;
                hasLeader = true;
                leading_idx = idx;
            }

            if (hasLeader && idx != leading_idx)
            {
                if (hArray[leading_idx]->get_distance() - horseCurrentDistance > 30.0f)
                {
                    int bonus_speed = 15;
                    hArray[idx]->accelerate(bonus_speed);
                    horseCurrentDistance = hArray[idx]->get_distance();
                }
            }

            if (!winner && horseCurrentDistance >= track_length)
            {
                winner = true;
                trackWinnerIdx = idx;
                win_count++;
            }
        }

        display_track();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    delete[] horses_turns;

    if (win_count == 1)
    {
        std::cout << "Horse no." << hArray[trackWinnerIdx]->get_horsenum() << " wins!\n";
    }
    else
    {
        std::cout << "Tie!\n";
    }
    std::cout << "Elapsed time: " << elapsed_time << "s\n";
}

// Constructor for creating new track
Track::Track(float lenT, int nH)
    : total_horses(nH),
      horse_count(0),
      track_length(lenT),
      elapsed_time(0.0f),
      trackWinnerIdx(-1)
{
    total_horses = (total_horses > maxHorses) ? maxHorses : total_horses;
    for (int j = 0; j < total_horses; j++)
    {
        hArray[j] = new Horse(horse_count++, this);
    }
}

// Display all horses with fences
void Track::display_track()
{
    drawfence();
    for (int i = 0; i < horse_count; i++)
    {
        hArray[i]->display_horse();
    }
    drawfence();
}

// Clean up dynamically allocated horses
Track::~Track()
{
    for (int i = 0; i < total_horses; i++)
    {
        delete hArray[i];
    }
}

int Track::choose_horse() const
{
    int chosenHorse;
    do
    {
    std::cout << "Choose a horse (0-" << horse_count-1 << "):";
    chosenHorse = SafeInput::safeIntInput();
    } while (chosenHorse < 0 || chosenHorse > horse_count-1);
    return chosenHorse;
}

int Track::getWinnerIdx() const
{
    return trackWinnerIdx;
}
void drawfence()
{
    const int len = 100;
    for (int i = 0; i < len; i++)
    {
        std::cout << "=";
    }
    std::cout << std::endl;
}