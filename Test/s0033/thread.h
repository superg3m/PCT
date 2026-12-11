#include <ThreadClass.h>
class BabyEagleThread : public Thread {
    public: BabyEagleThread(Semaphore * in_pots, bool * pots, int tid, int m) : in_pots {
        in_pots
    }, pots {
        pots
    }, tid {
        tid
    }, m {
        m
    }, Thread("Baby") {
    };
    private: inline static Mutex filled_to_lock = Mutex("filled_to");
    inline static int filled_to = 0;
    Semaphore * in_pots;
    int bowl_num;
    bool * pots;
    int tid;
    int m;
    void ready_to_eat();
    void finish_eating();
    void ThreadFunc();
};
class MotherEagleThread : public Thread {
    public: MotherEagleThread(BabyEagleThread * * baby_eagles, Semaphore * in_pots, bool * pots, int n, int m, int t) : baby_eagles {
        baby_eagles
    }, in_pots {
        in_pots
    }, pots {
        pots
    }, n {
        n
    }, m {
        m
    }, t {
        t
    }, Thread("mother") {
    };
    private: BabyEagleThread * * baby_eagles;
    Semaphore * in_pots;
    int n, m, t;
    bool * pots;
    void goto_sleep();
    void food_ready(int feeding_no);
    void ThreadFunc();
};
