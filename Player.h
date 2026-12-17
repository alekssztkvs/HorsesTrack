#ifndef PLAYER_H
#define PLAYER_H

class Track;

class Player
{
    private:
        const float defaultMoney = 5000.0F;
        Track *theTrack;
        float bankAccount;

    public:
        Player() : theTrack(nullptr), bankAccount(defaultMoney) {}
        Player(float m): theTrack(nullptr), bankAccount(m) {}
        void run_horses();
        float make_a_bet();
        bool finishGame();
        ~Player();

};
#endif