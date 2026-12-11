#ifndef _THREAD_H
#define _THREAD_H
#include <ThreadClass.h>
extern Semaphore * WakeUp;
extern Semaphore * FeedingPots;
extern Semaphore * SelectPot;
extern Semaphore * PotsFilled;
extern int fullPots;
extern int m;
extern int n;
extern int t;
extern int eating;
extern bool motherDone;
class BabyEagle : public Thread {
    public: void ready_to_eat();
    void finish_eating();
    BabyEagle(int i);
    private: char buff[200];
    int num;
    int m;
    int k;
    void ThreadFunc();
};
class MotherEagle : public Thread {
    public: void goto_sleep();
    void food_ready();
    MotherEagle(int i);
    public: char buff[200];
    int i;
    int k;
    int j;
    int feed;
    void ThreadFunc();
};
#endif
