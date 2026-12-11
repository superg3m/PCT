#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
extern Semaphore foodAvailable;
extern Semaphore wakeMother;
extern Semaphore babiesDone;
extern Mutex potMutex;
class MotherEagle : public Thread {
    public: MotherEagle(int feedings, int numPots, int numBabies);
    void ThreadFunc();
    static int wakingBaby;
    private: int totalFeedings;
    int numPots;
    int totalBabies;
    void go_to_sleep();
    void food_ready(int feeding);
    void rand_delay();
};
class BabyEagle : public Thread {
    public: BabyEagle(int id);
    void ThreadFunc();
    static int potsAvailable;
    static bool gameOver;
    private: int eagleID;
    int totalFeedings;
    int feedingPot;
    void ready_to_eat();
    void finish_eating();
    void random_delay();
};
#endif
