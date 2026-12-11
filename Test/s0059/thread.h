#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
#include <iostream>
class BabyEagle : public Thread {
    public: BabyEagle(int id, int * pots, int numPots, Semaphore & potsSem, Semaphore & motherSem, Mutex & mutex, int & feedCount, Mutex & printMutex, Semaphore & eatingCountSem, Semaphore & babyEaglesDoneSem, Semaphore & allPotsFilledSem, int & lastWakerId);
    void ThreadFunc();
    private: int id;
    int * pots;
    int numPots;
    Semaphore & potsSem;
    Semaphore & motherSem;
    Semaphore & eatingCountSem;
    Semaphore & babyEaglesDoneSem;
    Semaphore & allPotsFilledSem;
    int & lastWakerId;
    Mutex & mutex;
    int & feedCount;
    Mutex & printMutex;
    void ready_to_eat();
    void finish_eating();
};
class MotherEagle : public Thread {
    public: MotherEagle(int numPots, int * pots, Mutex & mutex, Semaphore & potsSem, Semaphore & motherSem, int & feedCount, Mutex & printMutex, Semaphore & babyEaglesDoneSem, Semaphore & allPotsFilledSem, int & lastWakerId, int numEagles);
    void ThreadFunc();
    private: int numPots;
    int * pots;
    int & lastWakerId;
    int initialFeedCount;
    int numEagles;
    Mutex & mutex;
    Semaphore & potsSem;
    Semaphore & motherSem;
    Semaphore & babyEaglesDoneSem;
    Semaphore & allPotsFilledSem;
    int & feedCount;
    Mutex & printMutex;
    void goto_sleep();
    void food_ready();
};
#endif
