#include <ThreadClass.h>
#include "thread.h"
#include <iostream>
#include <unistd.h>
#include <stdlib.h>
using namespace std;
Semaphore wake("mother", 0);
Semaphore pot("pot", 1);
Semaphore eat("eat", 0);
Mutex lock, findPot;
int eatCount = 1000000000;
int feedCount = 0;
int waker;
babyEagle::babyEagle(int pots, int * arr, int num, int feedings):m(pots), openPots(arr), n(num), t(feedings) {
}

void babyEagle::ThreadFunc() {
    char buf[256];
    int bufCount;
    Thread::ThreadFunc();
    bufCount = sprintf(buf, "%*sBaby Eagle %d started.\n", n, "", n);
    write(1, buf, bufCount);
    while (1) {
        Delay();
        ready_to_eat();
        int random = rand() % 5;
        for (int delay = 0; delay < random; delay ++) {
            Delay();
        }
        finish_eating();
    }
}

int babyEagle::ready_to_eat() {
    char buf[256];
    int bufCount;
    bufCount = sprintf(buf, "%*sBaby Eagle %d is ready to eat.\n", n, "", n);
    write(1, buf, bufCount);
    while (1) {
        for (int search = 0; search < m; search ++) {
            findPot.Lock();
            if (openPots[search] == 1) {
                bufCount = sprintf(buf, "%*sBaby Eagle %d is eating using feeding pot %d.\n", n, "", n, search);
                write(1, buf, bufCount);
                openPots[search] = 0;
                findPot.Unlock();
                return search;
            }
            findPot.Unlock();
        }
        pot.Wait();
        lock.Lock();
        if (eatCount >= m) {
            if (feedCount < t) {
                bufCount = sprintf(buf, "%*sBaby Eagle %d sees all the feeding pots are empty and wakes up the mother.\n", n, "", n);
                write(1, buf, bufCount);
            }
            waker = n;
            wake.Signal();
            eat.Wait();
        }
        lock.Unlock();
    }
    return - 1;
}

void babyEagle::finish_eating() {
    char buf[256];
    int bufCount;
    bufCount = sprintf(buf, "%*sBaby Eagle %d finishes eating.\n", n, "", n, m);
    write(1, buf, bufCount);
    lock.Lock();
    eatCount ++;
    if (eatCount == m) {
        pot.Signal();
    }
    lock.Unlock();
}

Mother::Mother(int pots, int * arr, int feedings):m(pots), openPots(arr), t(feedings) {
}

void Mother::ThreadFunc() {
    char buf[256];
    int bufCount;
    Thread::ThreadFunc();
    int feedingCount = 0;
    bufCount = sprintf(buf, "Mother eagle started\n");
    write(1, buf, bufCount);
    for (;;) {
        goto_sleep();
        Delay();
        food_ready();
        Delay();
    }
}

void Mother::goto_sleep() {
    char buf[256];
    int bufCount;
    bufCount = sprintf(buf, "Mother eagle takes a nap.\n");
    write(1, buf, bufCount);
    wake.Wait();
}

int Mother::food_ready() {
    char buf[256];
    int bufCount;
    feedCount ++;
    if (feedCount > t) {
        bufCount = sprintf(buf, "Mother eagle retires after serving %d feedings. Game ends!!!\n", t);
        write(1, buf, bufCount);
        Exit();
    }
    bufCount = sprintf(buf, "Mother eagle is awoken by baby eagle %d and starts preparing food.\n", waker);
    write(1, buf, bufCount);
    eatCount = 0;
    bufCount = sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", feedCount);
    write(1, buf, bufCount);
    for (int i = 0; i < m; i ++) {
        openPots[i] = 1;
    }
    eat.Signal();
    for (int i = 0; i < m - 1; i ++) {
        pot.Signal();
    }
    return feedCount;
}
