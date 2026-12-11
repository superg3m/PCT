#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/shm.h>
class thread : public Thread {
    public: thread(int role, int feedings, int pots, int eagles);
    private: int numBaby;
    int numFeedings;
    int numPots;
    int numEagles;
    key_t shmkey;
    int * shmptr;
    void ThreadFunc();
    void ready_to_eat();
    void finish_eating();
    void goto_sleep();
    void food_ready();
    void babyPlayGame();
    void motherPlayGame();
};
