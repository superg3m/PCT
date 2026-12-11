#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
#include <condition_variable>
#include <iostream>
#include <vector>
#include <semaphore.h>
#include <pthread.h>
#include <cstdio>
#include <unistd.h>
class MotherEagle {
    public: MotherEagle(int pots, int feedings);
    void goto_sleep();
    void prepare_food();
    void retire();
    private: int pots;
    int feedings;
    int feedings_done;
    int m_feedings;
    sem_t food_ready;
};
class BabyEagle {
    public: BabyEagle(int id);
    void start();
    void ready_to_eat();
    void start_eating(int pot_id);
    void finish_eating();
    int get_id() const;
    private: int id;
};
extern sem_t mother_sleep;
extern sem_t food_ready;
extern sem_t pots_full;
extern pthread_mutex_t wake_mutex;
#endif
