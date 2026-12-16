#ifndef TRACK_H
#define TRACK_H

const int CPF = 5;
const int maxHorses = 7;


void drawfence();

class Horse;

class Track
{
    private:
        Horse* hArray[maxHorses];
        int total_horses;
        int horse_count;
        const float track_length;
        float elapsed_time;
        int trackWinnerIdx;
    public:
        Track(float lenT, int nH);
        ~Track();
        void display_track();
        void run();
        float get_track_len() const;
        int choose_horse() const;
        int getWinnerIdx() const;
};



#endif