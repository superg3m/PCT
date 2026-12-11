#include <ThreadClass.h>
extern Semaphore * Get_Pot;
extern Semaphore * Wake_Mom;
extern Semaphore * Mom_Asleep;
extern Semaphore * Queue;
extern Semaphore * Timeout;
extern Semaphore * Pot_Empty;
extern int babyEag;
extern int Done;
extern int feedings;
extern int feedPots;
extern int Available_Pots;
class MotherEagle : public Thread {
    public: MotherEagle(int f, int b);
    void goto_sleep(void);
    void food_ready(void);
    private: int i;
    int k;
    int j;
    int feed;
    int babies;
    char buf[100];
    void ThreadFunc();
};
class BabyEagle : public Thread {
    public: BabyEagle(int n);
    void ready_to_eat(void);
    void finish_eating(void);
    private: void ThreadFunc();
    int num;
    int m;
    int k;
    char buf[100];
};
