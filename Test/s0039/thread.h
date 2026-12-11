#include <ThreadClass.h>
class eagle : public Thread {
    public: eagle(int procNum, int bowls, int rounds, int * openBowls, int * filledBowls, Mutex * oBowlsLock, Mutex * fBowlsLock, Semaphore * wakeSignal, Mutex * checkLock, int * currentRound);
    private: int procNum;
    int bowls;
    int rounds;
    int * openBowls;
    int * filledBowls;
    char * spacing;
    int * currentRound;
    int end;
    Mutex * oBowlsLock;
    Mutex * fBowlsLock;
    Semaphore * wakeSignal;
    Mutex * printLock;
    void ThreadFunc();
    void ready_to_eat(int * openBowls, int * filledBowls, Mutex * oBowlsLock, Mutex * fBowlsLock, Semaphore * wakeSignal, Mutex * checkLock);
};
