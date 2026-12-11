#pragma once
#include "/local/eit-linux/apps/ThreadMentor/include/ThreadClass.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <bits/stdc++.h>
#include <cmath>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <ctype.h>
#include <stdarg.h>
using namespace std;
int writef(const char * string,...);
class BabyEagle : public Thread {
    public: BabyEagle(int i);
    private: void ThreadFunc();
    int ready_to_eat();
    void finish_eating();
    int id;
};
class MomEagle : public Thread {
    public: MomEagle(int t, int m, int n);
    private: void ThreadFunc();
    void goto_sleep();
    void food_ready(int m);
    int t;
    int m;
    int n;
};
