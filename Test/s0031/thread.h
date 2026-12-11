#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
extern int m, n, t;
extern int pots_in_use;
extern bool woke_mother;
extern bool mother_retired;
extern Mutex * mutex;
extern Semaphore * pots_available;
extern Semaphore * pots_filled;
class MotherEagle : public Thread {
    public: MotherEagle();
    void ThreadFunc();
    private: void goto_sleep();
    void food_ready(int n);
};
class BabyEagle : public Thread {
    public: BabyEagle(int eagle_id);
    void ThreadFunc();
    private: void ready_to_eat();
    void finish_eating();
    int id;
};
#endif
