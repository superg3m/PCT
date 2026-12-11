#include <ThreadClass.h>
class Baby : public Thread {
    public: Baby(int id, int pot_count, int * pots, Semaphore * * potsems, Semaphore * mutex, Semaphore * baby_go, Semaphore * mother_go, int * signal_id, Semaphore * iom);
    private: int id;
    int c;
    int pot;
    int * pots;
    Semaphore * * potsems;
    Semaphore * mutex;
    Semaphore * baby_go;
    Semaphore * mother_go;
    string space;
    Semaphore * iom;
    int * signal_id;
    void ThreadFunc();
    void ready_to_eat();
    void finish_eating();
};
class Mother : public Thread {
    public: Mother(int feedings, int pot_count, int * pots, Semaphore * * potsems, Semaphore * mutex, Semaphore * baby_go, Semaphore * mother_go, int * baby_id, Semaphore * iom);
    private: int f;
    int c;
    int * pots;
    Semaphore * * potsems;
    Semaphore * mutex;
    Semaphore * baby_go;
    Semaphore * mother_go;
    int * baby_id;
    Semaphore * iom;
    void ThreadFunc();
    void goto_sleep();
    void food_ready(int);
};
