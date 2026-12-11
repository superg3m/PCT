#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
#include <iostream>
#include <string>
#include <unistd.h>
extern Semaphore potAccess;
extern Semaphore wakeMother;
extern Semaphore motherSleep;
extern Semaphore foodReady;
extern int availablePots;
extern bool motherWoken;
extern int wakerBabyEagle;
extern int activeEaters;
extern bool motherRetire;
extern bool final_print;
extern Mutex printMutex;
class BabyEagle : public Thread {
    public: BabyEagle(int id) : id(id) {
    }
    void ThreadFunc();
    private: int id;
    void ready_to_eat();
    void finish_eating();
    void printIndented(const std::string & message);
};
class MotherEagle : public Thread {
    public: MotherEagle(int numFeedings, int numPots) : numFeedings(numFeedings), numPots(numPots), feedCount(0) {
    }
    void ThreadFunc();
    private: int numFeedings;
    int numPots;
    int feedCount;
    void goto_sleep();
    void food_ready();
};
#endif
