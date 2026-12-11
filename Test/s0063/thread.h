#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
extern Semaphore feedingPots;
extern Semaphore motherWakeup;
extern Semaphore motherReady;
extern Semaphore eatPermission;
extern Mutex potLock;
extern bool wakeSignalSent;
extern Mutex wakeSignalLock;
extern Mutex outputLock;
class MotherEagle : public Thread {
    public: MotherEagle(int numFeedings, int pots);
    void ThreadFunc();
    private: int totalFeedings;
    int potCount;
    int feedingsCompleted;
};
class BabyEagle : public Thread {
    public: BabyEagle(int id);
    void ThreadFunc();
    private: int eagleID;
};
#endif
