#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
extern int potCount;
extern int feedPots;
extern int babyEag;
extern int feedings;
extern Semaphore * PotMutex;
extern Semaphore * PotsAvailable;
extern Semaphore * WakeMom;
extern Semaphore * BabyExit;
extern char momDone;
void printWrap(char buf[100]);
class MotherEagle : public Thread {
    public: MotherEagle(int f);
    void goto_sleep(void);
    void food_ready(void);
    private: int i;
    int k;
    int feed;
    char buf[100];
    void ThreadFunc() override;
    void printWrap(char *);
};
class BabyEagle : public Thread {
    public: BabyEagle(int n);
    void ready_to_eat(void);
    void finish_eating(void);
    private: void ThreadFunc() override;
    void printWrap(char *);
    int num;
    int k;
    char buf[100];
};
#endif
