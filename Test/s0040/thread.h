#include <ThreadClass.h>
extern char mother_done;
extern int baby;
extern int feedings;
extern int feed_pot_count;
extern int pot_count;
extern Semaphore * Eat;
extern Semaphore * Hungry;
extern Semaphore * Pot;
extern Semaphore * Wakeup;
class MotherEagleThread : public Thread {
    public: MotherEagleThread(int feed_count);
    void goto_sleep(void);
    void food_ready(void);
    private: void ThreadFunc();
    int feed;
};
class BabyEagleThread : public Thread {
    public: BabyEagleThread(int baby_eagle_count);
    void ready_to_eat(void);
    void finish_eating(void);
    private: void ThreadFunc();
    int baby_count;
};
