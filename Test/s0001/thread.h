#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
extern Semaphore * wake;
extern Semaphore * potMutex;
extern Semaphore * ready;
extern Semaphore * sleeping;
extern Semaphore * emp;
extern Semaphore * mutex;
extern int done;
extern int pots;
extern int potNum;
extern int emptPots;
class MotherEagle : public Thread {
    public: MotherEagle(int n);
    void goto_sleep();
    void food_ready();
    private: int feeds;
    void ThreadFunc();
};
class BabyEagle : public Thread {
    public: BabyEagle(int n);
    void ready_to_eat();
    void finish_eating();
    private: int num;
    void ThreadFunc();
};
#endif
