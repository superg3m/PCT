#ifndef _THREADS_H
#define _THREADS_H
#include <ThreadClass.h>
extern int fullPots;
extern Semaphore * pots;
extern Mutex * wannaCallMother;
extern Mutex * waitForMother;
extern Semaphore * wakeMother;
extern Semaphore * retirementLock;
extern int wakingBaby;
class MotherThread : public Thread {
    public: MotherThread(int PotsToFill, int TimesToFeed);
    void goto_sleep();
    void food_ready();
    private: void ThreadFunc();
    int timesFilled;
    int timesToFeed;
    int potsToFill;
    int isRetTime;
    char buf[128] = {
        0
    };
    int charsToPrint = 0;
};
class BabyThread : public Thread {
    public: BabyThread(int Id);
    void ready_to_eat();
    void finish_eating();
    private: void ThreadFunc();
    int id;
    MotherThread * mother;
    char buf[128] = {
        0
    };
    int charsToPrint = 0;
};
#endif
