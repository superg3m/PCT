#include <ThreadClass.h>
class MotherEagleThread : public Thread {
    public: MotherEagleThread(Semaphore * a, Semaphore * b, int c, int d, int e, int * f, bool * g, int h, int * i, Semaphore * j, Semaphore * k);
    private: void ThreadFunc();
    void goto_sleep();
    void food_ready();
    Semaphore * wakeMom;
    Semaphore * potsEmpty;
    Semaphore * potLimit;
    int numFeedings;
    int numPots;
    int feedingsCount;
    int * numFilled;
    bool * doneFeeding;
    int numBabies;
    int * babiesExited;
    Semaphore * momDone;
};
class BabyEagleThread : public Thread {
    public: BabyEagleThread(Semaphore * a, Mutex * b, Semaphore * c, Semaphore * d, int * e, int f, bool * g, int * h, Semaphore * i);
    private: void ThreadFunc();
    void ready_to_eat();
    void finished_eating();
    Semaphore * potLimit;
    Mutex * eat;
    Semaphore * wakeMom;
    Semaphore * potsEmpty;
    int * numFilled;
    int id;
    bool * doneFeeding;
    int * babiesExited;
    Semaphore * momDone;
};
