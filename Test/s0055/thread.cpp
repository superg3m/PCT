#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "thread.h"
#include <math.h>
int wakingBaby = - 1;
int feedings = 0;
int fullPots;
int eating = 0;
Mutex * mutex;
Mutex * sleepingMutex;
Semaphore * waking;
Semaphore * sleeping;
Semaphore * beginEating;
mother::mother(int m, int t) {
    totalPots = m;
    totalFeedings = t;
}

void mother::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[100];
    int j = 0;
    sprintf(buf, "Mother eagle started.\n");
    write(1, buf, strlen(buf));
    while (1) {
        gotoSleep();
        j = rand() % 10;
        while (j < 10) {
            Delay();
            j ++;
        }
        foodReady();
        j = rand() % 10;
        while (j < 10) {
            Delay();
            j ++;
        }
    }
}

void mother::gotoSleep() {
    char buf[100];
    sprintf(buf, "Mother eagle takes a nap.\n");
    write(1, buf, strlen(buf));
    if (feedings != 0) {
        waking->Signal();
    }
    sleeping->Wait();
    if (feedings == totalFeedings) {
        sprintf(buf, "Mother eagle retires after serving %d feedings. Game is over!!!\n", feedings);
        write(1, buf, strlen(buf));
        Exit();
    } else {
        sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", wakingBaby);
        write(1, buf, strlen(buf));
    }
}

void mother::foodReady() {
    char buf[100];
    for (int i = 0; i < totalPots; i ++) {
        beginEating->Signal();
    }
    fullPots = totalPots;
    feedings ++;
    sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", feedings);
    write(1, buf, strlen(buf));
    waking->Signal();
};
babyEagle::babyEagle(int ID_Arg, int t) {
    ID = ID_Arg;
    totalFeedings = t;
}

void babyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[200];
    sprintf(buf, "%*s", ID, " ");
    sprintf(buf + strlen(buf), "Baby eagle %d started.\n", ID);
    write(1, buf, strlen(buf));
    while (1) {
        int j = rand() % 10;
        while (j < 10) {
            Delay();
            j ++;
        }
        getHungry();
        j = rand() % 10;
        while (j < 10) {
            Delay();
            j ++;
        }
        finishEating();
    }
}

void babyEagle::getHungry() {
    char buf[200];
    if (feedings < totalFeedings) {
        sprintf(buf, "%*s", ID, " ");
        sprintf(buf + strlen(buf), "Baby eagle %d is ready to eat.\n", ID);
        write(1, buf, strlen(buf));
    }
    mutex->Lock();
    if ((fullPots == 0) &&(eating == 0)) {
        sleepingMutex->Lock();
        sprintf(buf, "%*s", ID, " ");
        if (feedings < totalFeedings) {
            sprintf(buf + strlen(buf), "Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", ID);
            write(1, buf, strlen(buf));
        }
        wakingBaby = ID;
        sleeping->Signal();
        waking->Wait();
        mutex->Unlock();
        waking->Wait();
        sleepingMutex->Unlock();
        beginEating->Wait();
        mutex->Lock();
        sprintf(buf, "%*s", ID, " ");
        sprintf(buf + strlen(buf), "Baby eagle %d is eating using feeding pot %d.\n", ID, fullPots);
        write(1, buf, strlen(buf));
        eating ++;
        fullPots --;
        mutex->Unlock();
    } else {
        mutex->Unlock();
        beginEating->Wait();
        mutex->Lock();
        sprintf(buf, "%*s", ID, " ");
        sprintf(buf + strlen(buf), "Baby eagle %d is eating using feeding pot %d.\n", ID, fullPots);
        write(1, buf, strlen(buf));
        eating ++;
        fullPots --;
        mutex->Unlock();
    }
}

void babyEagle::finishEating() {
    char buf[200];
    mutex->Lock();
    eating --;
    sprintf(buf, "%*s", ID, " ");
    sprintf(buf + strlen(buf), "Baby eagle %d finishes eating.\n", ID);
    write(1, buf, strlen(buf));
    mutex->Unlock();
}
