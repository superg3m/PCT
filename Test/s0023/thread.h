#include <ThreadClass.h>
class BabyEagle : public Thread {
    public: BabyEagle(int ThreadNum, Mutex * * FeedingPots, Mutex * SleepMutex, int PotsRemaining);
    private: void ThreadFunc();
    void ready_to_eat(char * prefixStr);
    void finish_eating(char * prefixStr);
    int threadNum;
    Mutex * * feedingPots;
    Mutex * sleepMutex;
    int potsRemaining;
};
class MotherEagle : public Thread {
    public: MotherEagle(int Feedings, Mutex * * FeedingPots, Mutex * SleepMutex, int PotsRemaining);
    int lastBabyEagle;
    private: void ThreadFunc();
    void goto_sleep();
    void food_ready(int potsNum);
    int feedings;
    Mutex * * feedingPots;
    Mutex * sleepMutex;
    int potsRemaining;
    int feedingsDone;
};
