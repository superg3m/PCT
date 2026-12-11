#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
extern Semaphore * needFood;
extern Mutex * reading;
extern int awake;
extern int waker;
extern int timesFed;
extern int * potArray;
class mother : public Thread {
    public: mother(int i, int j, int f);
    private: int iteration;
    int feeding;
    int numberOfPots;
    char buf[200];
    void ThreadFunc();
    void gotoSleep();
    void foodReady();
};
class babyEagle : public Thread {
    public: babyEagle(int i, int j);
    private: int number;
    int numberOfPots;
    int index;
    char buf[200];
    void ThreadFunc();
    void readyToEat();
    void finishEating();
};
