#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "thread.h"
#include <climits>
#include <cmath>
Semaphore mutex("w", 1);
Semaphore emutex("t", 1);
Semaphore pmutex("z", 1);
Semaphore resume("mother", 0);
Semaphore wakemother("eagle", 0);
Semaphore alldone("food", 1);
Semaphore exitsem("exit", 0);
Semaphore increment_mutex("a", 1);
int potsavailable = 0;
int Awake = - 1;
int doneEat;
int exitcount;
int timetoretire;
int babywoke;
int all_done = 0;
thread::thread(int role, int feedings, int pots, int eagles) {
    numBaby = role;
    numFeedings = feedings;
    numPots = pots;
    numEagles = eagles;
}

void thread::ThreadFunc() {
    char buf[100];
    if (numBaby == 0) {
        doneEat = numPots;
        timetoretire = numFeedings;
        int size = snprintf(buf, 100, "Mother eagle started\n");
        write(1, buf, size);
        motherPlayGame();
    } else {
        int size = snprintf(buf, 100, "%*sBaby eagle %d started\n", numBaby, "", numBaby);
        write(1, buf, size);
        babyPlayGame();
    }
}

void thread::motherPlayGame() {
    char buf[100];
    int Delaytimer = 0;
    while (timetoretire != 0) {
        goto_sleep();
        Delay();
        food_ready();
        Delay();
    }
    exitsem.Wait();
    int size = snprintf(buf, 100, "Mother eagle retires after serving %d feedings. Game ends!!!\n", numFeedings);
    write(1, buf, size);
    Exit();
}

void thread::babyPlayGame() {
    char buf[100];
    int size = 0;
    while (1) {
        Delay();
        ready_to_eat();
        Delay();
        finish_eating();
    }
}

void thread::ready_to_eat() {
    char buf[100];
    int size = snprintf(buf, 100, "%*sBaby eagle %d is read to eat\n", numBaby, "", numBaby);
    write(1, buf, size);
    while (1) {
        pmutex.Wait();
        if (potsavailable>0) {
            size = snprintf(buf, 100, "%*sBaby eagle %d is eating using feeding pot %d.\n", numBaby, "", numBaby, potsavailable);
            write(1, buf, size);
            memset(buf, sizeof(int) * size, '\0');
            potsavailable --;
            pmutex.Signal();
            return;
        } else {
            pmutex.Signal();
            if (timetoretire == 0) {
                emutex.Wait();
                exitcount ++;
                if (exitcount == numEagles) {
                    exitsem.Signal();
                }
                emutex.Signal();
            }
            mutex.Wait();
            if (Awake == 0 && potsavailable == 0 && doneEat == numPots) {
                int size = snprintf(buf, 100, "Baby eagle %d sees all feeding pots are empty and wakes mother\n", numBaby);
                babywoke = numBaby;
                Awake = 1;
                write(1, buf, size);
                memset(buf, sizeof(int) * size, '\0');
                wakemother.Signal();
                resume.Wait();
                mutex.Signal();
            } else {
                mutex.Signal();
            }
        }
    }
}

void thread::finish_eating() {
    char buf[100];
    int size = snprintf(buf, 100, "%*sBaby eagle %d finishes eating\n", numBaby, "", numBaby);
    write(1, buf, size);
    increment_mutex.Wait();
    doneEat ++;
    if (doneEat >= numPots) {
        alldone.Signal();
    }
    increment_mutex.Signal();
}

void thread::goto_sleep() {
    char buf[100];
    int size = sprintf(buf, "Mother eagle takes a nap\n");
    write(1, buf, size);
    Awake = 0;
    wakemother.Wait();
    size = sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food\n", babywoke);
    write(1, buf, size);
}

void thread::food_ready() {
    alldone.Wait();
    char buf[100];
    int size = sprintf(buf, "Mother eagle say \"Feeding(%d)\"\n",((numFeedings - timetoretire) + 1));
    write(1, buf, size);
    timetoretire --;
    doneEat = 0;
    potsavailable = numPots;
    resume.Signal();
}
