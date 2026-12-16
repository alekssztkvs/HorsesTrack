#ifndef HORSE_H
#define HORSE_H

class Track;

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

class ComHorse : public Horse
{
     public:
        ComHorse(const Horse& h) : Horse(h)
        {}
        bool horse_tick(Horse* const hArr[], int count) override;
};

#endif