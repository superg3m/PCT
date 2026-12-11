#include <iostream>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <cmath>
#include <string.h>
#include <ThreadClass.h>
#include "thread.h"
#include <time.h>
int emptypots = 0;
int awakeMother = 0;
int feedingNumber = 1;
int exitflag = 0;
Semaphore * MotherSem = new Semaphore("M", 0);
Semaphore * BabySem = new Semaphore("B", 0);
Semaphore * Mutex = new Semaphore("Mutex", 1);
BabyEagleThread::BabyEagleThread(int eagleNum, int * potVector, int m, int t) :eagleNum(eagleNum), potVector(potVector), m(m), t(t) {
}

void BabyEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    while (1) {
        Delay();
        ready_to_eat(potVector, eagleNum, m, t);
        int n = random_delay();
        for (int j = 0; j < n; j ++) {
            Delay();
        }
        int i = 0;
        for (i = 0; i < m; i ++) {
            if (potVector[i] == 1) {
                potVector[i] = 0;
                char outputBuffer[1000];
                sprintf(outputBuffer, "\tBaby Eagle %d is eating using feeding pot %d.\n\n", eagleNum, i);
                write(1, outputBuffer, strlen(outputBuffer));
                memset(outputBuffer, 0, sizeof(outputBuffer));
                break;
            }
        }
        finish_eating(eagleNum, t);
    }
}

MotherEagleThread::MotherEagleThread(int t, int * potVector, int m, int n) :t(t), potVector(potVector), m(m), n(n) {
}

void MotherEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    while (feedingNumber <= t) {
        int awake = goto_sleep();
        Delay();
        food_ready(potVector, m, n, t);
        Delay();
        if (exitflag == 1) {
            char outputBuffer[1000];
            sprintf(outputBuffer, "Mother eagle retires after serving %d feedings. Game ends!!!\n\n", t);
            write(1, outputBuffer, strlen(outputBuffer));
            Exit();
        }
        Delay();
    }
}

int ready_to_eat(int potVector[], int threadNum, int m, int t) {
    if (t + 1 == feedingNumber) {
        BabySem->Wait();
    }
    char outputBuffer[1000];
    sprintf(outputBuffer, "\tBaby Eagle %d is ready to eat.\n\n", threadNum);
    write(1, outputBuffer, strlen(outputBuffer));
    memset(outputBuffer, 0, sizeof(outputBuffer));
    Mutex->Wait();
    emptypots = 0;
    for (int i = 0; i < m; i ++) {
        if (potVector[i] == 0) {
            emptypots ++;
        }
    }
    if (emptypots == m) {
        sprintf(outputBuffer, "\tBaby Eagle %d sees all feeding pots are empty and wakes up the mother.\n\n", threadNum);
        write(1, outputBuffer, strlen(outputBuffer));
        memset(outputBuffer, 0, sizeof(outputBuffer));
        MotherSem->Signal();
        sprintf(outputBuffer, "\tMother Eagle is awoke by baby eagle %d and starts preparing food.\n\n", threadNum);
        write(1, outputBuffer, strlen(outputBuffer));
        memset(outputBuffer, 0, sizeof(outputBuffer));
        BabySem->Wait();
    }
    Mutex->Signal();
    return 1;
}

void finish_eating(int threadNum, int t) {
    if (t + 1 == feedingNumber) {
        BabySem->Wait();
    }
    char outputBuffer[1000];
    sprintf(outputBuffer, "\tBaby Eagle %d finishes eating.\n\n", threadNum);
    write(1, outputBuffer, strlen(outputBuffer));
    memset(outputBuffer, 0, sizeof(outputBuffer));
}

int goto_sleep() {
    char outputBuffer[1000];
    sprintf(outputBuffer, "Mother Eagle takes a nap.\n\n");
    write(1, outputBuffer, strlen(outputBuffer));
    memset(outputBuffer, 0, sizeof(outputBuffer));
    MotherSem->Wait();
    emptypots = 0;
    return 1;
}

void food_ready(int potVector[], int m, int n, int t) {
    char outputBuffer[1000];
    for (int i = 0; i < m; i ++) {
        potVector[i] = 1;
    }
    sprintf(outputBuffer, "Mother Eagle says \"Feeding  (%d)\" .\n\n", feedingNumber);
    write(1, outputBuffer, strlen(outputBuffer));
    memset(outputBuffer, 0, sizeof(outputBuffer));
    BabySem->Signal();
    if (feedingNumber == t) {
        MotherSem->Wait();
        exitflag = 1;
    }
    feedingNumber ++;
}

int random_delay() {
    int N = 100;
    int value = rand() %(N + 1);
    return value;
}
