#ifndef THREAD_H
#define THREAD_H
#include <ThreadClass.h>
extern int m;
extern int t;
class MotherEagleThread : public Thread {
    public: MotherEagleThread(int m_val, int n_val, int t_val);
    private: char buf[2048];
    int n;
    int offset;
    void ThreadFunc();
};
class BabyEagleThread : public Thread {
    public: BabyEagleThread(int id_val);
    private: int id;
    char buf[2048];
    int offset;
    void ThreadFunc();
};
void ready_to_eat(int id);
void finish_eating(int id);
void goto_sleep();
void food_ready(int feeding_count);
#endif
