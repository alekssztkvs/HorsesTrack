#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
#include <algorithm>
#include <random>

const int CPF = 5;
const int maxHorses = 7;

void drawfence();

class Track; // forward declaring

class Horse
{
    private:
        const Track* ptrTrack;
        const int horse_number;
        float finish_time;
        float distance_run;

    public:
        Horse(const int n, const Track* ptrT):
        ptrTrack(ptrT),
        horse_number(n),
        finish_time(0.0),
        distance_run(0.0)
        {}
        virtual ~Horse()
        {}
        void moveHorse(float);
        float get_distance() const {return distance_run;}
        int get_horsenum() { return horse_number;}
        void display_horse();
        void accelerate(int);
        virtual bool horse_tick(Horse* const*, int)
        {
            return false;
        }
    
};
//Leader horse
class ComHorse : public Horse
{
    public:
        ComHorse(const Horse& h) : Horse(h)
        {
        }
        bool horse_tick(Horse* const hArr[], int count)
        {
            const int accel = 4;
            for (int i = 0; i < count; i++)
                if (this->get_distance() - hArr[i]->get_distance() < 30)
                {
                    this->accelerate(accel);
                    break;
                }
            return true;
        }
            
};

class Track
{
    private:
        Horse* hArray[maxHorses];
        int total_horses;
        int horse_count;
        const float track_length;
        float elapsed_time;
    public:
        Track(float lenT, int nH);
        ~Track();
        void display_track();
        void run();
        float get_track_len() const;

};

void Horse::display_horse()
{
    int track = (int)ptrTrack->get_track_len();
    int flatdist = (int)distance_run;
    int step = track/100;
    bool drawn = false;
    for(int i = 0; i < track; i += step)
    {
        if (i + step >= flatdist && i-step <= flatdist && !drawn)
        {
            std::cout << horse_number;
            drawn = true;
        }
        else
            std::cout << '-';
    }
    std::cout << std::endl;
}
//randomly move horse
void Horse::moveHorse(float elapsedTime)
{
    const int speed_range = 50;
    const float r = (float)(rand()% speed_range) / speed_range;

    const float trackLen = ptrTrack->get_track_len();

        distance_run += (float)((rand() % speed_range)+1) - r;
    if (distance_run > trackLen)
        distance_run = trackLen;
    finish_time = elapsedTime;
}
//randomly increase distance_run
void Horse::accelerate(int max)
{
    const int r = (rand() % max) + 1;
            distance_run += r;
            if (distance_run >= ptrTrack->get_track_len())
                distance_run = ptrTrack->get_track_len();
}

float Track::get_track_len() const
{
    return track_length;
}
//simulate track run
void Track::run()
{
    bool winner = false;
    int winner_idx;
    int win_count = 0;
    float distance = 0;
    float half_track = track_length / 2;
    int leading_idx;
    bool hasLeader = false;

    //make array of horse index
    int horses_turns[horse_count];
    for (int i = 0; i < horse_count; i++)
        horses_turns[i] = i;

    while (!winner)

    {
        //select horse turns randomly
        std::shuffle(horses_turns, horses_turns + horse_count, std::default_random_engine(time(0)));
        elapsed_time += 1.75;
        for (int i = 0; i < horse_count; i++)
        {
            //random index from 0 -> horse_count
            int idx = horses_turns[i];
            hArray[idx]->moveHorse(elapsed_time);
            //leader speeds up if other horses are near
            if (hasLeader)
                hArray[i]->horse_tick(hArray, horse_count);
            float horseCurrentDistance = hArray[idx]-> get_distance();
            //find leader
            if (horseCurrentDistance > distance)
            {
                distance = horseCurrentDistance;
                leading_idx = i;
            }
            // on the half track distance select leader
            if (distance >= half_track && !hasLeader)
            {
                Horse* upgraded = new ComHorse(*hArray[i]);
                delete hArray[i];
                hArray[i] = upgraded;
                hasLeader = !hasLeader;
                leading_idx = i;
            }
            // if leader is present and are far from other horses, other horses speed up
            if (hasLeader && i != leading_idx)
            {
                if (hArray[leading_idx]->get_distance() - horseCurrentDistance > 30)
                {
                    int bonus_speed = 15;
                    hArray[idx]->accelerate(bonus_speed);
                    //adjust current distance to acceleration
                    horseCurrentDistance = hArray[i]->get_distance();
                }
            }
            //determine winner
            if(!winner && horseCurrentDistance >= track_length)
            {
                winner = true;
                winner_idx = idx;
                win_count++;
            }
            
           
        }
        //draw track and wait
        display_track();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    if (win_count == 1)
        std::cout << "Horse no." << hArray[winner_idx]->get_horsenum() << " wins!\n";
    else
        std::cout << "Tie!\n";
    std::cout << "Elapsed time: " << elapsed_time << "s\n";
}
//constructor for creating new track
Track::Track(float lenT, int nH) :
    track_length(lenT),
    total_horses(nH),
    horse_count (0),
    elapsed_time(0.0)
{
    total_horses = (total_horses > maxHorses) ? maxHorses : total_horses;
    for (int j = 0; j < total_horses; j++)
        hArray[j] = new Horse(horse_count++, this);
}
//display all horses with fences
void Track::display_track()
{
    drawfence();
    for (int i = 0; i < horse_count; i++)
    {
        hArray[i]->display_horse();
    }
    drawfence();
}
//cleaning memory, because hArray is an array of pointers to horse
Track::~Track()
{
    for (int i = 0; i < total_horses; i++)
        delete hArray[i];
}


int main()
{
    srand(time(0));
    float length;
    int total;
    const int horse_max = 7;
    std::cout << "Enter distance (1000 min - 10000 max):";
    std::cin >> length;
    std::cout << "Enter horses(from 1 to 7):";
    std::cin >> total;
    if (length < 1000 || length > 10000)
        length = 1000;
    if (total < 1)
        total = 1;
    total = (total > horse_max) ? horse_max : total;

    Track theTrack(length, total);
    theTrack.run();

    return 0;

}


void drawfence()
{
    int len = 100;
    for (int i = 0; i < len; i++)
        std::cout << "=";
    std::cout << std::endl;
}