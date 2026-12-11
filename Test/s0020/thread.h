#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <vector>
#include <cmath>
#include <sys/wait.h>
#include <mutex>
using namespace std;
extern vector<int> pots;
extern int emptyPots;
extern int feedUs;
extern mutex s;
extern mutex alert;
extern mutex uCanEat;
extern mutex wake;
extern mutex emptyMutex;
class Baby : public Thread {
    public: Baby(int eagle);
    private: int e;
    bool ate;
    void ready_to_eat();
    void finish_eating();
    void ThreadFunc();
};
class Mother : public Thread {
    public: Mother(int feeds);
    private: int f;
    void goto_sleep();
    void food_ready();
    void ThreadFunc();
};
