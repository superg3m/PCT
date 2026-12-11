#include <iostream>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "thread.h"
char momDone = 0;
int potCount;
MotherEagle::MotherEagle(int f) : feed(f) {
}

void MotherEagle::goto_sleep() {
    sprintf(buf, "Mother eagle takes a nap.\n");
    write(1, buf, strlen(buf));
    WakeMom->Wait();
}

void MotherEagle::food_ready() {
    static int feeding_count = 0;
    feeding_count ++;
    potCount = feedPots;
    sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", feeding_count);
    write(1, buf, strlen(buf));
    for (int i = 0; i < feedPots; i ++) {
        Queue->Signal();
    }
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    sprintf(buf, "Mother eagle started.\n");
    write(1, buf, strlen(buf));
    for (int i = 0; i < feed; i ++) {
        goto_sleep();
        for (int i = 0; i <(rand() % 500 + 250); i ++) {
            Delay();
        }
        food_ready();
    }
    sprintf(buf, "Mother eagle retires after serving %d feedings. Game is over!!!\n", feed);
    write(1, buf, strlen(buf));
    momDone = 1;
}

BabyEagle::BabyEagle(int n) : num(n) {
}

void BabyEagle::ready_to_eat() {
    sprintf(buf, "%*sBaby eagle %d ready to eat.\n", num, "", num);
    write(1, buf, strlen(buf));
    Queue->Wait();
    GetPot->Wait();
    if (potCount > 0) {
        sprintf(buf, "%*sBaby eagle %d is eating using feeding pot %d.\n", num, "", num, potCount);
        write(1, buf, strlen(buf));
        potCount --;
    }
    if (potCount == 0 && ! momDone) {
        sprintf(buf, "%*sBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", n> write(1, buf, strlen(buf)); sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", num); write(1, buf, strlen(buf)); WakeMom->Signal();
    }
    GetPot->Signal();
}

void BabyEagle::finish_eating() {
    sprintf(buf, "%*sBaby eagle %d finishes eating.\n", num, "", num); write(1, buf, strlen(buf)); Eating->Signal();
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc(); sprintf(buf, "%*sBaby eagle %d started.\n", num, "", num); write(1, buf, strlen(buf)); while (! momDone) {
        for (int i = 0; i <(rand() % 1000 + 500); i ++) {
            Delay();
        }
        ready_to_eat(); for (int i = 0; i <(rand() % 500 + 250); i ++) {
            Delay();
        }
        finish_eating(); if (momDone) break;
    }
}
