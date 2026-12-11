#include <ThreadClass.h>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
class mother : public Thread {
    public: mother(int m, int t);
    void goto_sleep(void);
    void food_ready(int bins, int t);
    private: int bins;
    int feedings;
    void ThreadFunc();
};
class baby : public Thread {
    public: baby(int i);
    void ready_to_eat(void);
    void finish_eating(void);
    private: int name;
    void ThreadFunc();
};
