#ifndef _THREAD_H
#define _THREAD_H
#include <ThreadClass.h>
#include <vector>
class BabyEagle;
class MotherEagle;
class ThreadGlobals {
    public: static Mutex printMutex;
    static Semaphore * * feedingPots;
    static Semaphore motherSleep;
    static Semaphore foodReady;
    static Mutex wakeupMutex;
    static Mutex potCountMutex;
    static int availablePots;
    static bool * potStatus;
    static int feedingCount;
    static bool motherRetired;
    static int numPots;
};
class BabyEagle : public Thread {
    public: BabyEagle(int id, int m, int t);
    ~ BabyEagle();
    private: void ThreadFunc();
    int eagleId;
    int numPots;
    int maxFeedings;
    int ready_to_eat();
    void finish_eating(int potId);
};
class MotherEagle : public Thread {
    public: MotherEagle(int m, int t);
    ~ MotherEagle();
    private: void ThreadFunc();
    int numPots;
    int maxFeedings;
    void goto_sleep();
    void food_ready();
};
#endif
