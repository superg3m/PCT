#ifndef _THREAD_H
#define _THREAD_H
#include <ThreadClass.h>
class MotherEagle : public Thread {
    public: MotherEagle(int TotalFeedings, int * FeedingPots, int PotCount, int BabyCount);
    private: void ThreadFunc();
    int totalFeedings;
    int * feedingPots;
    int potCount;
    int babyCount;
};
class BabyEagle : public Thread {
    public: BabyEagle(int Id, int * FeedingPots, int potCount);
    private: void ThreadFunc();
    int id;
    int * feedingPots;
    int potCount;
};
#endif
