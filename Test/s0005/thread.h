#include <ThreadClass.h>
class MotherEagle : public Thread {
    public: MotherEagle(int pots, int feedings);
    void ThreadFunc();
    void goto_sleep();
    void food_ready();
    void retire();
    int total_pots;
    Mutex pot_access;
    private: int total_feedings;
};
class BabyEagle : public Thread {
    public: MotherEagle * motherReference;
    BabyEagle(int uid, MotherEagle * mother, int eat_index);
    int baby_eagle_uid;
    int eat_index;
    private: void ThreadFunc();
    void ready_to_eat();
    void finished_eating();
};
