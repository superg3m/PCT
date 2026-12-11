#include <ThreadClass.h>
#include <stdbool.h>
extern Semaphore * MomAwake;
extern Semaphore * GettingPot;
extern Semaphore * OccupiedPots;
extern Semaphore * waiting;
extern Semaphore * GameOver;
extern Semaphore * foodCheck;
extern Semaphore * potFilling;
extern bool retired;
extern int numPots;
extern int numBabies;
extern int retireCount;
extern int fullpots;
extern int babyDone;
extern int numFeedings;
class MotherEagle : public Thread {
    public: MotherEagle(int retire);
    void goto_sleep();
    void food_ready();
    private: char outBuf[256];
    int randNum;
    int retireCount;
    void ThreadFunc();
};
class BabyEagle : public Thread {
    public: BabyEagle(int Num);
    void ready_to_eat(bool retire);
    void finish_eating();
    private: char outBuf[256];
    int babyNum;
    void ThreadFunc();
};
