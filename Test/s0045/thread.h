#ifndef _THREAD_H
#define _THREAD_H
#include <ThreadClass.h>
class MotherEagle : public Thread {
    public: MotherEagle(int m, int t, int n, Semaphore * potsEmpty, Semaphore * wakeupMother, Mutex * lock, int * portions, bool * motherIsSleeping, bool * gameOver, int * waitingBabies, int * waitingBabiesCount, Mutex * outputLock);
    void ThreadFunc();
    private: int m;
    int t;
    int n;
    int currentFeeding;
    Semaphore * potsEmpty;
    Semaphore * wakeupMother;
    Mutex * lock;
    int * portions;
    bool * motherIsSleeping;
    bool * gameOver;
    int * waitingBabies;
    int * waitingBabiesCount;
    Mutex * outputLock;
};
class BabyEagle : public Thread {
    public: BabyEagle(int id, int m, Semaphore * potsEmpty, Semaphore * wakeupMother, Semaphore * potsAvailable, Mutex * lock, int * portions, bool * motherIsSleeping, bool * gameOver, int * waitingBabies, int * waitingBabiesCount, bool * potsInUse, Mutex * outputLock);
    void ThreadFunc();
    private: int id;
    int m;
    Semaphore * potsEmpty;
    Semaphore * wakeupMother;
    Semaphore * potsAvailable;
    Mutex * lock;
    int * portions;
    bool * motherIsSleeping;
    bool * gameOver;
    int * waitingBabies;
    int * waitingBabiesCount;
    bool * potsInUse;
    Mutex * outputLock;
};
#endif
