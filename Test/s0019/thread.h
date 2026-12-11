#ifndef _EAGLE_H
#define _EAGLE_H
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <ThreadClass.h>
class BabyThread : public Thread {
    public: BabyThread(int baby_num, int num_babies, Semaphore * food_avail, int * full_avail_pots, int * curr_eating, int * awoken_by, Mutex * check_pots, Semaphore * mother_done, Semaphore * wake_mother, int * babies_exited, Semaphore * mother_left);
    private: void ThreadFunc();
    int baby_num;
    int num_babies;
    Semaphore * food_avail;
    int * full_avail_pots;
    int * curr_eating;
    int * awoken_by;
    Mutex * check_pots;
    Semaphore * mother_done;
    Semaphore * wake_mother;
    int * babies_exited;
    Semaphore * mother_left;
};
class MotherThread : public Thread {
    public: MotherThread(int * awoken_by, int * full_avail_pots, int num_pots, int feedings, Semaphore * wake_mother, Semaphore * mother_done, Semaphore * mother_left);
    private: void ThreadFunc();
    int * awoken_by;
    int * full_avail_pots;
    int num_pots;
    int feedings;
    Semaphore * mother_done;
    Semaphore * wake_mother;
    Semaphore * mother_left;
};
#endif
