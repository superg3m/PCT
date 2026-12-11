#ifndef _THREAD_H
#define _THREAD_H
#include <ThreadClass.h>
class Baby : public Thread {
    public: Baby(int id, int feedings);
    void ready_to_eat();
    void finish_eating();
    private: int babyNum;
    int feedingNum;
    void ThreadFunc();
};
class Mother : public Thread {
    public: Mother(int feedings);
    void goto_sleep();
    void food_ready();
    private: int totalFeedings;
    void ThreadFunc();
};
#endif
