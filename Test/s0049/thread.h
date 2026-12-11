#ifndef THREAD_H_
#define THREAD_H_
#include <ThreadClass.h>
void safe_write(const char * msg);
enum class State {
    Empty, Full, InUse
};
typedef struct Pot {
    State state;
    bool counted;
    Mutex * pot;
}

Pot;
class Mother : public Thread {
    public : Mother(int m, int n, int t);
    int m, n, t;
    Pot * pots;
    int empty_pots;
    int feedings_done;
    Semaphore * wake_up;
    Semaphore * eating_done;
    Semaphore * food_available;
    Semaphore * done;
    Mutex * feeding_pots_mutex;
    Mutex * pot_count_mutex;
    Semaphore * all_done;
    Semaphore * terminated;
    bool mother_awake;
    bool preparing_food;
    bool finished;
    private: void ThreadFunc();
    void goto_sleep();
    void food_ready();
};
class Eagle : public Thread {
    public : Eagle(int id_, Mother * mother_);
    private: int id;
    int pot_eating;
    int completed_eagles;
    Mother * mother;
    void ThreadFunc();
    void ready_to_eat();
    void finish_eating();
};
#endif
