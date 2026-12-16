#ifndef PLAYER_H
#define PLAYER_H

class Track;

class Player
{
    private:
        Track *theTrack;

    public:
        Player() : theTrack(nullptr) {}
        void run_horses();
        ~Player();

};
#endif