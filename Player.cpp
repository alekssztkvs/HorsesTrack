#include "Player.h"
#include "Track.h"
#include "Safeinput.h"

#include <iostream>
#include <limits>
#include <ctime>

const std::streamsize SafeInput::max = std::numeric_limits<std::streamsize>::max();

void Player::run_horses()
{
std::srand(static_cast<unsigned int>(std::time(nullptr)));

    float length = 0.0f;
    int total = 0;
    const int horse_max = 7;
    while (bankAccount > 0)
    {
    std::cout << "Enter distance (1000 min - 10000 max):";
    length = SafeInput::safeFloatInput();
    std::cout << "Enter horses(from 2 to 7):";
    total = SafeInput::safeIntInput();

    if (length < 1000.0f || length > 10000.0f)
    {
        length = 1000.0f;
    }
    if (total < 2)
    {
        total = 2;
    }
    total = (total > horse_max) ? horse_max : total;
    theTrack = new Track(length, total);
    float player_bet = make_a_bet();
    int player_selected_horse = theTrack->choose_horse(); 
    theTrack->run();
    if (player_selected_horse == theTrack->getWinnerIdx())
    {
        bankAccount += player_bet*2;
    }
    delete theTrack;
    theTrack = nullptr;
    if (finishGame())
        break;

    }
}

Player::~Player()
{
    delete theTrack;
    theTrack = nullptr;
}

float Player::make_a_bet()
{
    float bet;
    do {
        std::cout << "Your bank: $" << bankAccount << std::endl;
        std::cout << "Make a bet: "; bet = SafeInput::safeFloatInput();
        if (bet >= bankAccount || bet <= 0)
        {
            std::cout << "Invalid amount\n";
            continue;
        } 
    } while(bet >= bankAccount || bet <= 0);

    bankAccount -= bet;
    return bet;
}

bool Player::finishGame()
{
    const int exit_code = 2;
    std::cout << "Play one more game (1 - yes " << exit_code << " - no)? : ";
    int ans = SafeInput::safeIntInput();
    return ans == exit_code;
}