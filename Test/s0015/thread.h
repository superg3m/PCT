#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
class BabyEagle : public Thread {
    public: BabyEagle(int id);
    private: void ThreadFunc();
    void ready_to_eat();
    void finish_eating();
    int eagleId;
    int potId;
};
class MotherEagle : public Thread {
    public: MotherEagle(int maxPots, int maxFeedings);
    private: void ThreadFunc();
    void goto_sleep();
    void food_ready();
    int totalPots;
    int maxFeedings;
};
extern Semaphore * mutex;
extern Semaphore * wakeupSem;
extern Semaphore * foodReadySem;
extern Semaphore * printMutex;
extern Semaphore * startupSync;
extern bool * feedingPots;
extern int numPots;
extern int numEagles;
extern int feedingCount;
extern int activeEaters;
extern int wakingEagle;
extern bool motherActive;
#endif
