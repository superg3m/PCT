#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
extern Semaphore momSleep;
extern Semaphore doneEat;
extern Semaphore podLine;
extern Semaphore podOpen;
extern Mutex writeMutex;
extern Semaphore temp;
extern int podCounter;
extern bool ext;
class MotherEagle : public Thread {
    public: MotherEagle(int pods, int bThreads, int feedCycles);
    private: char m_buf[255];
    int l = 0;
    int m_pods = 0;
    int m_babies = 0;
    int m_cycles = 0;
    int cycleIndex = 0;
    void ThreadFunc();
    void goto_sleep();
    void food_ready();
};
class BabyEagle : public Thread {
    public: BabyEagle(int threadNum);
    private: char m_buf[255];
    int l = 0;
    const int m_tNum;
    int eatIndex = - 1;
    void ThreadFunc();
    void ready_to_eat();
    void finish_eating();
    void printe(const char * format, ...);
};
#endif
