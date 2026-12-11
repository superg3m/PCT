#include <cstdio>
#include <cstring>
#include <iostream>
#include <ThreadClass.h>
#include <assert.h>
#include "thread.h"
extern int * feedingPots;
extern Mutex * * feedingPotsLock;
extern Semaphore * motherNap;
extern Semaphore * babyAlerted;
extern int babyAlertedNum;
extern Semaphore * eat;
extern int fullPots;
extern Mutex * fullPotsLock;
extern Semaphore * doneEating;
extern Semaphore * lastFeeding;
extern int motherRetired;
extern Semaphore * motherLock;
extern int m, n, t;
BabyEagle::BabyEagle(int num) {
    eagleNum = num;
}

void finish_eating(int i) {
    feedingPotsLock[i]->Unlock();
    doneEating->Signal();
    if (motherRetired) {
        lastFeeding->Signal();
    }
}

int ready_to_eat(int eagleNum, char buf[200]) {
    eat->Wait();
    int fullPotsCopy;
    fullPotsLock->Lock();
    fullPots -= 1;
    fullPotsCopy = fullPots;
    fullPotsLock->Unlock();
    if (fullPotsCopy >= 0) {
        for (int i = 0; i < m; i ++) {
            feedingPotsLock[i]->Lock();
            if (feedingPots[i] == 1) return i;
            else {
                feedingPotsLock[i]->Unlock();
            }
        }
    } else if (fullPotsCopy == - 1) {
        for (int z = 0; z < m; z ++) {
            doneEating->Wait();
        }
        int buffIndex = 0;
        for (int i = 0; i < eagleNum; i ++) {
            int bytesWritten = sprintf(buf + buffIndex, " ");
            buffIndex += bytesWritten;
        }
        babyAlerted->Wait();
        babyAlertedNum = eagleNum;
        sprintf(buf + buffIndex, "Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", eagleNum);
        write(1, buf, strlen(buf));
        motherNap->Signal();
        babyAlerted->Wait();
    }
    return ready_to_eat(eagleNum, buf);
    ;
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[200];
    int buffIndex = 0;
    for (int i = 0; i < eagleNum; i ++) {
        int bytesWritten = sprintf(buf + buffIndex, " ");
        buffIndex += bytesWritten;
    }
    sprintf(buf + buffIndex, "Baby eagle %d started.\n", eagleNum);
    write(1, buf, strlen(buf));
    while (1) {
        if (motherRetired && fullPots <= 0) {
            Exit();
        }
        for (int i = - 1; i <(int) 5 * drand48(); i ++) Delay();
        buffIndex = 0;
        for (int i = 0; i < eagleNum; i ++) {
            int bytesWritten = sprintf(buf + buffIndex, " ");
            buffIndex += bytesWritten;
        }
        sprintf(buf + buffIndex, "Baby eagle %d is ready to eat.\n", eagleNum);
        write(1, buf, strlen(buf));
        int j = ready_to_eat(eagleNum, buf);
        buffIndex = 0;
        for (int i = 0; i < eagleNum; i ++) {
            int bytesWritten = sprintf(buf + buffIndex, " ");
            buffIndex += bytesWritten;
        }
        sprintf(buf + buffIndex, "Baby eagle %d is eating using feeding pot %d.\n", eagleNum, j);
        write(1, buf, strlen(buf));
        for (int i = - 1; i <(int) 5 * drand48(); i ++) Delay();
        feedingPots[j] = 0;
        buffIndex = 0;
        for (int i = 0; i < eagleNum; i ++) {
            int bytesWritten = sprintf(buf + buffIndex, " ");
            buffIndex += bytesWritten;
        }
        sprintf(buf + buffIndex, "Baby eagle %d finishes eating.\n", eagleNum);
        write(1, buf, strlen(buf));
        finish_eating(j);
    }
    Exit();
}

MotherEagle::MotherEagle(int num) {
    feedingCycles = num;
    feeding = 1;
}

void goto_sleep() {
    babyAlerted->Signal();
    motherNap->Wait();
}

void food_ready() {
    fullPotsLock->Lock();
    fullPots = m;
    fullPotsLock->Unlock();
    for (int i = 0; i <= m; i ++) {
        eat->Signal();
    }
    babyAlerted->Signal();
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[200];
    sprintf(buf, "Mother eagle started.\n");
    write(1, buf, strlen(buf));
    while (feedingCycles > 0) {
        sprintf(buf, "Mother eagle takes a nap.\n");
        write(1, buf, strlen(buf));
        goto_sleep();
        sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", babyAlertedNum);
        write(1, buf, strlen(buf));
        for (int i = - 1; i <(int) 5 * drand48(); i ++) Delay();
        for (int i = 0; i < m; i ++) {
            feedingPotsLock[i]->Lock();
            feedingPots[i] = 1;
            feedingPotsLock[i]->Unlock();
        }
        sprintf(buf, "Mother eagle says \"Feeding (%d)\".\n", feeding);
        write(1, buf, strlen(buf));
        if (feeding == t) {
            motherRetired = 1;
        }
        food_ready();
        for (int i = - 1; i <(int) 5 * drand48(); i ++) Delay();
        feedingCycles -= 1;
        feeding += 1;
    }
    for (int k = 0; k < m; k ++) {
        lastFeeding->Wait();
    }
    sprintf(buf, "Mother eagle retires after serving %d feedings. Game is over!!!\n", t);
    write(1, buf, strlen(buf));
    Exit();
}
