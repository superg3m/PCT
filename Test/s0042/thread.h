#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
#include <iostream>
#include <cstdlib>
extern Semaphore * pots_sem;
extern Semaphore * mother_sleep_sem;
extern Mutex * wake_mutex;
extern Mutex * pots_mutex;
extern Mutex * mother_woken_mutex;
extern int feedings_count;
extern int available_pots;
class MotherEagle : public Thread {
    public: MotherEagle(int t, int m);
    bool done;
    private: void ThreadFunc();
    void goto_sleep(int eagle_num);
    void food_ready();
    int total_feedings;
    int pot_count;
};
class BabyEagle : public Thread {
    public: BabyEagle(int id, int t, MotherEagle * mom);
    private: void ThreadFunc();
    void ready_to_eat();
    void finish_eating();
    int eagle_id;
    int total_feedings;
    MotherEagle * mother;
};
#endif
