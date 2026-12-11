#ifndef _PREFIX_H
#define _PREFIX_H
#include <ThreadClass.h>
class MotherEagle : public Thread {
    public: MotherEagle(int feedings, int m, int n);
    private: void ThreadFunc();
    void goto_sleep();
    void food_ready();
    void end();
    int cur_total_feedings = 0;
    int total_feedings;
    int total_pots;
    int baby_eagles;
    int to_feed = - 1;
};
class BabyEagle : public Thread {
    public: BabyEagle(int num, int m);
    private: void ThreadFunc();
    void ready_to_eat();
    void finish_eating();
    int id;
    int cur_pot = - 1;
    int total_pots;
    int total_feedings;
};
#endif
