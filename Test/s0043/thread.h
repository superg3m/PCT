#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
#include <stdlib.h>
#include <ctime>
extern int m;
extern int n;
extern int t;
class babyEagle: public Thread {
    public: babyEagle(int id);
    private: int eagleNum;
    void ThreadFunc();
    void readyToEat();
    void finishEating();
};
class motherEagle: public Thread {
    public: motherEagle();
    private: void ThreadFunc();
};
#endif
