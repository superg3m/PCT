#include <sstream>
#include <ThreadClass.h>
class BabyThread : public Thread {
    public: BabyThread(int id);
    private: void ThreadFunc();
    int ID;
    stringstream buff;
    void print_on_cout();
    void add_spaces();
    void ready_to_eat();
    void finish_eating();
};
class MamaThread : public Thread {
    public: MamaThread(int totPots, int feedings);
    private: void ThreadFunc();
    int Pots;
    int Feedings;
    stringstream buff;
    void print_on_cout();
    void goto_sleep();
    void food_ready();
};
