#ifndef PROGRAM3_THREAD_H
#define PROGRAM3_THREAD_H
#include <sstream>
#include <ThreadClass.h>
class babyThread : public Thread {
    public: babyThread(int M, int Num) {
        m = M;
        num = Num;
    };
    private: stringstream buf;
    int m, num;
    void ThreadFunc();
    int ready_to_eat();
    void finish_eating();
};
class motherThread : public Thread {
    public: motherThread(int M, int Feedings) {
        feedings = Feedings;
        m = M;
        currFeed = 0;
    };
    private: stringstream buf;
    int feedings, m, currFeed;
    void ThreadFunc();
    void goto_sleep();
    void food_ready();
};
#endif
