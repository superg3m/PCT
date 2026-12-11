#include <ThreadClass.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <math.h>
#include "./thread.h"
Semaphore * hasFood = nullptr;
Mutex * check = nullptr;
int * fpots = nullptr;
int hunting = 0;
int finder = 0;
eagle::eagle(int id, int pot) {
    this->id = id;
    this->p = pot;
}

int eagle::readyToEat() {
    int i = 0;
    int numfeeding = 0;
    int numfull = 0;
    sprintf(bemsg, "%*sBaby Eagle %d is ready to eat\n", id * 4, "", id);
    write(1, bemsg, strlen(bemsg));
    check->Lock();
    while (i<p) {
        if (fpots[i] == 1) {
            fpots[i] = 2;
            numfeeding ++;
            sprintf(bemsg, "%*sBaby Eagle %d Starts Eating from Pot %d\n", id * 4, "", id, i + 1);
            write(1, bemsg, strlen(bemsg));
            check->Unlock();
            break;
        } else if (fpots[i] == 2) {
            numfeeding ++;
        } else if (fpots[i] == 0) {
            i ++;
        }
    }
    check->Unlock();
    if ((i == p) &&(numfeeding == 0)) {
        return - 1;
    } else {
        return i;
    }
}

void eagle::finishEat(int r) {
    fpots[r] = 0;
    sprintf(bemsg, "%*sBaby Eagle %d finishes eating\n", id * 4, "", id);
    write(1, bemsg, strlen(bemsg));
    return;
}

void eagle::ThreadFunc() {
    Thread::ThreadFunc();
    char bemsg[256];
    sprintf(bemsg, "%*sBaby eagle %d Started\n", id, "", id);
    write(1, bemsg, strlen(bemsg));
    while (1) {
        Delay();
        int r = readyToEat();
        if (r == - 1) {
            if (hunting == 0) {
                hunting = 1;
                hasFood->Signal();
                finder = id;
                sprintf(bemsg, "%*sBaby eagle %d finds no food and wakes up the mother\n", id * 4, "", id);
                write(1, bemsg, strlen(bemsg));
            } else if (hunting == 2) {
                Exit();
            }
        } else {
            Delay();
            finishEat(r);
        }
    }
    Exit();
}

motherEagle::motherEagle(int feed, int p) {
    feedings = feed;
    this->p = p;
}

void motherEagle::goToSleep() {
    sprintf(memsg, "Mother Eagle Takes a Nap\n");
    write(1, memsg, strlen(memsg));
    hasFood->Wait();
    return;
}

void motherEagle::foodReady() {
    for (int i; i<p; i ++) {
        fpots[i] = 1;
    }
    hunting = 0;
    return;
}

void motherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    sprintf(memsg, "Mother Eagle is Created\n");
    write(1, memsg, strlen(memsg));
    c = 1;
    while (c <= feedings) {
        goToSleep();
        check->Lock();
        sprintf(memsg, "Mother Eagle is awoken by Baby Eagle %d and starts preparing food\n", finder);
        write(1, memsg, strlen(memsg));
        Delay();
        foodReady();
        sprintf(memsg, "Mother Eagle says \"finished feeding (%d)\"\n", c);
        write(1, memsg, strlen(memsg));
        c ++;
        check->Unlock();
        Delay();
    }
    goToSleep();
    hunting = 2;
    Exit();
}
