#include <ThreadClass.h>
#include <iostream>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "thread.h"
#include <stdio.h>
#include <iostream>
#include <string.h>
int randNum;
MotherEagle::MotherEagle(int retire) :retireCount(retire) {
}

BabyEagle::BabyEagle(int baby) :babyNum(baby) {
}

void MotherEagle::goto_sleep(void) {
    printf("Mother eagle takes a nap.\n");
    MomAwake->Wait();
}

void MotherEagle::food_ready(void) {
    potFilling->Signal();
    fullpots = numPots;
    for (int i = 1; i <= numPots; i ++) {
        waiting->Signal();
    }
}

void BabyEagle::ready_to_eat(bool retire) {
    foodCheck->Wait();
    if (!(numFeedings > retireCount) && fullpots == 0) {
        for (int i = 1; i <= numPots; i ++) {
            OccupiedPots->Wait();
        }
        for (int i = 0; i < babyNum; i ++) {
            snprintf(outBuf, 256, " ");
            write(1, outBuf, strlen(outBuf));
        }
        snprintf(outBuf, 256, "Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", babyNum);
        write(1, outBuf, strlen(outBuf));
        MomAwake->Signal();
        snprintf(outBuf, 256, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", babyNum);
        write(1, outBuf, strlen(outBuf));
        potFilling->Wait();
    }
    foodCheck->Signal();
    waiting->Wait();
    GettingPot->Wait();
    if (numFeedings > retireCount) {
        if (fullpots > 0) {
            for (int i = 0; i < babyNum; i ++) {
                snprintf(outBuf, 256, " ");
                write(1, outBuf, strlen(outBuf));
            }
            snprintf(outBuf, 256, "Baby Eagle %d is eating using feeding pot %d.\n", babyNum, fullpots);
            write(1, outBuf, strlen(outBuf));
            fullpots --;
            for (int i = 0; i < babyNum; i ++) {
                snprintf(outBuf, 256, " ");
                write(1, outBuf, strlen(outBuf));
            }
            snprintf(outBuf, 256, "Baby Eagle %d has finished eating.\n", babyNum);
            write(1, outBuf, strlen(outBuf));
            babyDone --;
            if (babyDone == 0) {
                GameOver->Signal();
            }
            GettingPot->Signal();
            waiting->Signal();
            Exit();
        } else {
            babyDone --;
            if (babyDone == 0) {
                GameOver->Signal();
            }
            GettingPot->Signal();
            waiting->Signal();
            Exit();
        }
    }
    for (int i = 0; i < babyNum; i ++) {
        snprintf(outBuf, 256, " ");
        write(1, outBuf, strlen(outBuf));
    }
    snprintf(outBuf, 256, "Baby Eagle %d is eating using feeding pot %d.\n", babyNum, fullpots);
    write(1, outBuf, strlen(outBuf));
    fullpots --;
    if (numFeedings > retireCount) {
        for (int i = 0; i < babyNum; i ++) {
            snprintf(outBuf, 256, " ");
            write(1, outBuf, strlen(outBuf));
        }
        snprintf(outBuf, 256, "Baby Eagle %d has finished eating.\n", babyNum);
        write(1, outBuf, strlen(outBuf));
        babyDone --;
        if (babyDone == 0) {
            GameOver->Signal();
        }
        GettingPot->Signal();
        waiting->Signal();
        Exit();
    }
    GettingPot->Signal();
}

void BabyEagle::finish_eating(void) {
    OccupiedPots->Signal();
}

void MotherEagle::ThreadFunc() {
    numFeedings = 1;
    Thread::ThreadFunc();
    snprintf(outBuf, 256, "Mother Eagle has Started.\n");
    write(1, outBuf, strlen(outBuf));
    srand(time(NULL));
    while (numFeedings <= retireCount) {
        goto_sleep();
        randNum = rand() % 2000;
        for (int i = 0; i < randNum; i ++) {
            Delay();
        }
        snprintf(outBuf, 256, "Mother eagle says \"Feeding (%d)\".\n", numFeedings);
        write(1, outBuf, strlen(outBuf));
        numFeedings ++;
        food_ready();
        randNum = rand() % 2000;
        for (int i = 0; i < randNum; i ++) {
            Delay();
        }
    }
    retired = true;
    GameOver->Wait();
    snprintf(outBuf, 256, "Mother eagle retires after serving %d feedings. Game is over!!!\n", retireCount);
    write(1, outBuf, strlen(outBuf));
    Exit();
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    for (int i = 0; i < babyNum; i ++) {
        snprintf(outBuf, 256, " ");
        write(1, outBuf, strlen(outBuf));
    }
    snprintf(outBuf, 256, "Baby Eagle %d has Started\n", babyNum);
    write(1, outBuf, strlen(outBuf));
    srand(time(NULL));
    while (1) {
        randNum = rand() % 2000;
        for (int i = 0; i < randNum; i ++) {
            Delay();
        }
        for (int i = 0; i < babyNum; i ++) {
            snprintf(outBuf, 256, " ");
            write(1, outBuf, strlen(outBuf));
        }
        snprintf(outBuf, 256, "Baby Eagle %d is ready to eat\n", babyNum);
        write(1, outBuf, strlen(outBuf));
        ready_to_eat(retired);
        randNum = rand() % 2000;
        for (int i = 0; i < randNum; i ++) {
            Delay();
        }
        finish_eating();
        for (int i = 0; i < babyNum; i ++) {
            snprintf(outBuf, 256, " ");
            write(1, outBuf, strlen(outBuf));
        }
        snprintf(outBuf, 256, "Baby Eagle %d has finished eating\n", babyNum);
        write(1, outBuf, strlen(outBuf));
    }
    Exit();
}
