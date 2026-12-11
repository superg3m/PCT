#include <ThreadClass.h>
#include <iostream>
#include "thread.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <vector>
#include <cmath>
#include <sys/wait.h>
#include <mutex>
using namespace std;
vector<int> pots = {
    0
};
int emptyPots;
int feedUs = 0;
mutex s, alert, uCanEat, wake, emptyMutex;
bool done = false;
Baby::Baby(int eagle) {
    e = eagle;
}

void Baby::ready_to_eat() {
    char buf[100];
    string indent = string(e, ' ');
    lock_guard<mutex> lock(s);
    for (int i = 0; i < pots.size(); i ++) {
        if (pots[i] == 1) {
            sprintf(buf, "%sBaby eagle %d is eating using feeding pot %d.\n", indent.c_str(), e, i + 1);
            write(1, buf, strlen(buf));
            pots[i] = 0;
            ate = true;
            return;
        }
    }
    emptyMutex.lock();
    if (emptyPots == pots.size()) {
        emptyMutex.unlock();
        wake.lock();
        if (! done) {
            sprintf(buf, "%sBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", indent.c_str(), e);
            write(1, buf, strlen(buf));
            feedUs = e;
        }
        alert.unlock();
        uCanEat.lock();
    } else {
        emptyMutex.unlock();
    }
    return;
}

void Baby::finish_eating() {
    emptyPots ++;
    if (emptyPots == pots.size()) {
        wake.unlock();
    }
    return;
}

void Baby::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[100];
    string indent = string(e, ' ');
    ate = true;
    sprintf(buf, "%sBaby eagle %d started.\n", indent.c_str(), e);
    write(1, buf, strlen(buf));
    while (1) {
        if (ate) {
            Delay();
            sprintf(buf, "%sBaby eagle %d is ready to eat!\n", indent.c_str(), e);
            write(1, buf, strlen(buf));
            ate = false;
        }
        ready_to_eat();
        if (ate) {
            Delay();
            sprintf(buf, "%sBaby eagle %d finishes eating.\n", indent.c_str(), e);
            write(1, buf, strlen(buf));
            finish_eating();
        }
    }
    Exit();
}

Mother::Mother(int feeds) {
    f = feeds;
}

void Mother::goto_sleep() {
    alert.lock();
    return;
}

void Mother::food_ready() {
    emptyPots = 0;
    uCanEat.unlock();
    return;
}

void Mother::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[100];
    wake.lock();
    emptyPots = pots.size();
    alert.lock();
    uCanEat.lock();
    sprintf(buf, "Mother eagle started.\n");
    write(1, buf, strlen(buf));
    wake.unlock();
    for (int i = 1; i <= f; i ++) {
        sprintf(buf, "Mother eagle takes a nap.\n");
        write(1, buf, strlen(buf));
        goto_sleep();
        sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", feedUs);
        write(1, buf, strlen(buf));
        feedUs = 0;
        Delay();
        for (int j = 0; j < pots.size(); j ++) {
            pots[j] = 1;
        }
        sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", i);
        write(1, buf, strlen(buf));
        food_ready();
        Delay();
    }
    done = true;
    alert.lock();
    Exit();
}
