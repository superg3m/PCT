#include <ThreadClass.h>
#include <sstream>
class MotherEagle : public Thread {
    public: MotherEagle(int m, int t);
    void ThreadFunc();
    void goto_sleep();
    void food_ready();
    bool is_terminated() const;
    Semaphore mother_sleep;
    Semaphore pots_ready;
    Mutex mutex;
    int pots_remaining;
    private: int feedings_left;
    int pots;
    bool terminated;
};
class BabyEagle : public Thread {
    public: BabyEagle(int id, MotherEagle * mother);
    void ThreadFunc();
    private: int id;
    MotherEagle * mother;
    void ready_to_eat();
    void finish_eating();
    std::string id_indent();
};
