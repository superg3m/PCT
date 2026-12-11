#include <ThreadClass.h>
#include <iostream>
extern int wakingBaby;
extern int feedings;
extern int fullPots;
extern int eating;
extern Mutex * mutex;
extern Mutex * sleepingMutex;
extern Semaphore * waking;
extern Semaphore * sleeping;
extern Semaphore * beginEating;
class mother : public Thread {
    public: mother(int m, int t);
    private: int totalPots;
    int totalFeedings;
    int sentinel;
    void ThreadFunc();
    void gotoSleep();
    void foodReady();
};
class babyEagle : public Thread {
    public: babyEagle(int ID_Arg, int t);
    private: int ID;
    int totalFeedings;
    void ThreadFunc();
    void getHungry();
    void finishEating();
};
