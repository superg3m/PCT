#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "./thread.h"
#define DELAY
Semaphore * needFood;
Mutex * reading;
int awake = 0;
int waker;
int timesFed;
int * potArray;
mother::mother(int i, int j, int f) {
    iteration = i;
    numberOfPots = j;
    feeding = f;
}

void mother::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[100];
    sprintf(buf, "Mother eagle started.\n");
    write(1, buf, strlen(buf));
    while (iteration < feeding) {
        gotoSleep();
        reading->Lock();
        sprintf(buf, "Mother eagle is awoken by baby eagle %d and starts preparing food.\n", waker);
        write(1, buf, strlen(buf));
        Delay();
        foodReady();
        reading->Unlock();
        Delay();
    }
    gotoSleep();
    awake = 2;
    Exit();
}

void mother::gotoSleep() {
    awake = 0;
    sprintf(buf, "Mother eagle takes a nap.\n");
    write(1, buf, strlen(buf));
    needFood->Wait();
    return;
}

void mother::foodReady() {
    for (int i = 0; i < numberOfPots; i ++) {
        potArray[i] = 2;
    }
    iteration ++;
    timesFed ++;
    sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", iteration);
    write(1, buf, strlen(buf));
    return;
}

babyEagle::babyEagle(int i, int j) {
    number = i;
    numberOfPots = j;
}

void babyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    sprintf(buf, "%*sBaby Eagle %d started\n", number, "", number);
    write(1, buf, strlen(buf));
    while (1) {
        Delay();
        readyToEat();
        if (awake == 2) {
            Exit();
        }
        Delay();
        finishEating();
    }
    Exit();
}

void babyEagle::readyToEat() {
    index = - 1;
    int numberOfZeros = 0;
    int numberFeeding = 0;
    if ((awake == 1) ||(awake == 2)) {
        return;
    }
    sprintf(buf, "%*sBaby eagle %d is ready to eat.\n", number, "", number);
    write(1, buf, strlen(buf));
    reading->Lock();
    for (int i = 0; i < numberOfPots; i ++) {
        if (potArray[i] == 2) {
            potArray[i] = 1;
            index = i;
            numberFeeding ++;
            sprintf(buf, "%*sBaby eagle %d is eating using feeding pot %d\n", number, "", number, i);
            write(1, buf, strlen(buf));
            reading->Unlock();
            break;
        } else if (potArray[i] == 1) {
            numberFeeding ++;
        } else if (potArray[i] == 0) {
            numberOfZeros ++;
        }
    }
    if ((numberOfZeros == numberOfPots) &&(numberFeeding == 0) &&(awake == 0)) {
        awake = 1;
        waker = number;
        needFood->Signal();
        sprintf(buf, "%*sBaby eagle %d sees all feeding pots are empty and wakes up the mother\n", number, "", number);
        write(1, buf, strlen(buf));
    }
    reading->Unlock();
    return;
}

void babyEagle::finishEating() {
    if ((awake == 1) ||(awake == 2) ||(index == - 1)) {
        return;
    }
    potArray[index] = 0;
    sprintf(buf, "%*sBaby eagle %d finishes eating.\n", number, "", number);
    write(1, buf, strlen(buf));
    return;
}
