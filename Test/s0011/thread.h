#include <ThreadClass.h>
extern Semaphore * Queue;
extern Semaphore * WakeMom;
extern Semaphore * Eating;
extern Semaphore * GetPot;
extern char momDone;
extern int feedPots;
extern int potCount;
class MotherEagle : public Thread {
    public: MotherEagle(int f);
    void goto_sleep(void);
    void food_ready(void);
    private: int feed;
    char buf[100];
    void ThreadFunc();
};
class BabyEagle : public Thread {
    public: BabyEagle(int n);
    void ready_to_eat(void);
    void finish_eating(void);
    private: int num;
    void ThreadFunc();
    char buf[100];
};
