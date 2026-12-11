#ifndef _THREAD_H
#define _THREAD_H
#include <ThreadClass.h>
extern Semaphore * wakeMotherEagle;
extern Semaphore * motherEagleSleeping;
extern Semaphore * hungryBabyEagle;
extern Semaphore * eagleEating;
extern Semaphore * eaglesMutex;
extern int feedingPotCount;
extern int fullFeedingPotCount;
extern int momIsDone;
class babyEagles : public Thread {
    public: babyEagles(int number);
    void ready_to_eat();
    void finish_eating();
    private: int eagleNum;
    void ThreadFunc();
};
class motherEagle : public Thread {
    public: motherEagle(int amount);
    void goto_sleep();
    void food_ready();
    private: int fill;
    void ThreadFunc();
};
#endif
