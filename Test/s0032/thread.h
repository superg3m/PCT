#include <ThreadClass.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <math.h>
extern Semaphore * hasFood;
extern Mutex * check;
extern int * fpots;
extern int hunting;
extern int finder;
class eagle : public Thread {
    public: eagle(int id, int pot);
    private: int id;
    int p;
    char bemsg[256];
    int readyToEat();
    void finishEat(int r);
    void ThreadFunc();
};
class motherEagle : public Thread {
    public: motherEagle(int feedings, int p);
    private: int feedings, p, c;
    char memsg[256];
    void goToSleep();
    void foodReady();
    void ThreadFunc();
};
