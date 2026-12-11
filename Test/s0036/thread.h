#ifndef THREAD_H
#define THREAD_H
#include <pthread.h>
#include <ThreadClass.h>
extern Semaphore feeding_pots_empty;
extern Semaphore mother_asleep;
extern Semaphore mutex_lock;
extern int available_pots;
extern int feedings_remaining;
class MotherEagle : public Thread {
    public: MotherEagle(int total_feedings);
    void ThreadFunc();
    private: int total_feedings;
    void goto_sleep();
    void food_ready();
};
class BabyEagle : public Thread {
    public: BabyEagle(int id);
    void ThreadFunc();
    private: int id;
    void ready_to_eat();
    void finish_eating();
};
#endif
