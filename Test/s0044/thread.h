#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
extern Semaphore * potLock;
extern Semaphore * availablePots;
extern Semaphore * motherSleep;
extern Semaphore * motherFeeding;
extern Semaphore * wakeLock;
extern Semaphore * printLock;
extern int emptyPotCount;
extern int feedingCount;
extern int totalFeedings;
extern bool motherRetired;
extern bool motherAwake;
extern bool * potStatus;
extern bool * potInUse;
void syncPrint(const std::string & msg, int indent);
class BabyEagle : public Thread {
    public: BabyEagle(int id, int num_pots);
    private: int eagleId;
    int numPots;
    void ThreadFunc();
    int ready_to_eat();
    void finish_eating(int pot);
};
class MotherEagle : public Thread {
    public: MotherEagle(int num_pots, int num_feedings);
    private: int numPots;
    int numFeedings;
    void ThreadFunc();
    void goto_sleep();
    void food_ready();
};
