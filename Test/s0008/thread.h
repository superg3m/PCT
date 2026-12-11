#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
extern int m, t, n, feedingsLeft, potsFilled;
extern bool retired;
extern Semaphore motherSleep, potFull;
extern Mutex potMutex, motherWakeMutex, printMutex;
class MotherEagle : public Thread {
    public: MotherEagle();
    private: void ThreadFunc();
    void goto_sleep();
};
class BabyEagle : public Thread {
    public: BabyEagle(int id);
    private: int id;
    void ThreadFunc();
    void ready_to_eat();
    void finish_eating();
};
#endif
