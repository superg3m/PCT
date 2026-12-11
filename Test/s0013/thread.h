#ifndef _THREAD_H
#define _THREAD_H
#include <ThreadClass.h>
extern int feedingPots;
extern bool over;
extern Semaphore * Pots;
extern Semaphore * PotLock;
extern Semaphore * Wake;
extern Semaphore * WakeLock;
class BabyEagleThread : public Thread {
    public: BabyEagleThread(int i);
    void ready_to_eat();
    void finish_eating(int i);
    private: void ThreadFunc();
    int i;
};
class MotherEagleThread : public Thread {
    public: MotherEagleThread(int t, int m);
    void goto_sleep();
    void food_ready(int m, int t);
    private: void ThreadFunc();
    int t;
    int m;
};
#endif
