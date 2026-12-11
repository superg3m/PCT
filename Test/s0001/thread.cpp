#include <ThreadClass.h>
#include "thread.h"
#include <iostream>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
int done;
int waker;
int emptPots;
MotherEagle::MotherEagle(int n) {
    feeds = n;
}

void MotherEagle::goto_sleep() {
    char buf[100];
    sprintf(buf, "Mother eagle takes a nap.\n");
    write(1, buf, strlen(buf));
    sleeping->Signal();
    wake->Wait();
    sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", waker);
    write(1, buf, strlen(buf));
}

void MotherEagle::food_ready() {
    potNum = pots;
    emptPots = 0;
    ready->Signal();
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[100];
    sprintf(buf, "Mother eagle started.\n");
    write(1, buf, strlen(buf));
    int random;
    for (int i = 0; i < feeds; i ++) {
        goto_sleep();
        srand(time(NULL));
        random = rand() % 100;
        for (int j = 0; j < random; j ++) {
            Delay();
        }
        sprintf(buf, "Mother eagle says feeding (%d)\n", i + 1);
        write(1, buf, strlen(buf));
        if (i == feeds - 1) {
            done = 1;
        }
        food_ready();
        srand(time(NULL));
        random = rand() % 100;
        for (int j = 0; j < random; j ++) {
            Delay();
        }
    }
    emp->Wait();
    sprintf(buf, "Mother eagle retires after serving %d feedings. Game ends!\n", feeds);
    write(1, buf, strlen(buf));
    Exit();
}

BabyEagle::BabyEagle(int n) {
    num = n;
}

void BabyEagle::ready_to_eat() {
    char buf[100];
    sprintf(buf, "%*cBaby eagle %d ready to eat.\n", num, ' ', num);
    write(1, buf, strlen(buf));
    potMutex->Wait();
    if (! done) {
        if (potNum == 0) {
            sleeping->Wait();
            emp->Wait();
            sprintf(buf, "%*cBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", num, ' ', num);
            write(1, buf, strlen(buf));
            waker = num;
            wake->Signal();
            ready->Wait();
        }
    }
    if (done) {
        if (potNum <= 0) {
            potMutex->Signal();
            Exit();
        }
    }
    sprintf(buf, "%*cBaby eagle %d is eating using feeding pot %d.\n", num, ' ', num, potNum);
    write(1, buf, strlen(buf));
    potNum --;
    potMutex->Signal();
}

void BabyEagle::finish_eating() {
    char buf[100];
    sprintf(buf, "%*cBaby eagle %d finishes eating.\n", num, ' ', num);
    write(1, buf, strlen(buf));
    mutex->Wait();
    emptPots ++;
    if (emptPots == pots) {
        emp->Signal();
    }
    mutex->Signal();
    if (done) {
        Exit();
    }
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[100];
    sprintf(buf, "%*cBaby eagle %d started.\n", num, ' ', num);
    write(1, buf, strlen(buf));
    int random;
    while (1) {
        srand(time(NULL));
        random = rand() % 100;
        for (int j = 0; j < random; j ++) {
            Delay();
        }
        ready_to_eat();
        srand(time(NULL));
        random = rand() % 100;
        for (int j = 0; j < random; j ++) {
            Delay();
        }
        finish_eating();
    }
}
