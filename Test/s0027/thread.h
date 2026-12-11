#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
extern int m;
extern int n;
extern int t;
extern int feedingsLeft;
extern bool motherRetired;
extern int potsLeft;
extern int wakingEagleID;
extern bool motherAwoken;
extern Semaphore motherSleep;
extern Semaphore potsAvailable;
extern Mutex mutex;
class MotherEagle : public Thread {
    public: MotherEagle(int feedings);
    private: void ThreadFunc();
    int totalFeedings;
};
class BabyEagle : public Thread {
    public: BabyEagle(int id);
    private: void ThreadFunc();
    int eagleID;
};
#endif
