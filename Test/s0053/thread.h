#include <ThreadClass.h>
#include <iostream>
using namespace std;
class babyEagle : public Thread {
    public: babyEagle(int pots, int * arr, int num, int feedings);
    private: void ThreadFunc();
    int ready_to_eat();
    void finish_eating();
    int m;
    int n;
    int * openPots;
    int t;
};
class Mother : public Thread {
    public: Mother(int pots, int * arr, int feedings);
    private: void ThreadFunc();
    void goto_sleep();
    int food_ready();
    int m;
    int t;
    int * openPots;
};
