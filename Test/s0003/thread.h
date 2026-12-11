#ifndef _PSTHREAD_H
#define _PSTHREAD_H
#define BUF_SIZE 255
#include <iostream>
#include <cmath>
#include <cstring>
#include <ThreadClass.h>
class MotherThread : public Thread {
    public: MotherThread(int numBabies, int feedings, int pots);
    void goToSleep();
    void foodReady(int feedingNum);
    private: void ThreadFunc();
    int numFeedings;
    int numPots;
};
class BabyThread : public Thread {
    public: BabyThread(int n, int pots);
    void readyToEat();
    void finishEating();
    private: void ThreadFunc();
    int num;
    int numPots;
    int pot;
};
#endif
