#include <ThreadClass.h>
class Mama : public Thread {
    public: Mama(int pot_count, int t);
    private: int total_pots;
    int feed_count;
    stringstream print_buff;
    void ThreadFunc();
    void goto_sleep();
    void food_ready();
    void print_to_cout();
};
class Baby : public Thread {
    public: Baby(int i);
    private: int my_num;
    int my_pot;
    stringstream print_buff;
    void ThreadFunc();
    void ready_to_eat();
    void finish_eating();
    void space_print();
    void print_to_cout();
};
