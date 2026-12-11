#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <time.h>
#include "thread.h"
BabyEagle::BabyEagle(int i) :num(i) {
    ThreadName.seekp(0, ios::beg);
}

MotherEagle::MotherEagle(int i) :feed(i) {
    ThreadName.seekp(0, ios::beg);
}

void BabyEagle::ready_to_eat() {
    char space = ' ';
    if (! motherDone) {
        sprintf(buff, "%*cBaby eagle %d is ready to eat.\n", num, space, num);
        write(STDOUT_FILENO, buff, strlen(buff));
    }
    FeedingPots->Wait();
    SelectPot->Wait();
    if (fullPots == 0) {
        while (eating > 0 || motherDone) {
            Delay();
        }
        sprintf(buff, "%*cBaby eagle %d sees all feeding pots empty and wakes up mother.\n", num, space, num);
        write(STDOUT_FILENO, buff, strlen(buff));
        WakeUp->Signal();
        sprintf(buff, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", num);
        write(STDOUT_FILENO, buff, strlen(buff));
        PotsFilled->Wait();
    }
    sprintf(buff, "%*cBaby eagle %d is eating from feeding pot %d\n", num, space, num, fullPots);
    write(STDOUT_FILENO, buff, strlen(buff));
    eating ++;
    fullPots --;
    SelectPot->Signal();
}

void BabyEagle::finish_eating() {
    char space = ' ';
    sprintf(buff, "%*cBaby eagle %d finishes eating.\n", num, space, num);
    write(STDOUT_FILENO, buff, strlen(buff));
    eating --;
    FeedingPots->Signal();
}

void MotherEagle::goto_sleep() {
    sprintf(buff, "Mother eagle takes a nap\n");
    write(STDOUT_FILENO, buff, strlen(buff));
    WakeUp->Wait();
}

void MotherEagle::food_ready() {
    fullPots = m;
    PotsFilled->Signal();
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char space = ' ';
    sprintf(buff, "%*cBaby eagle %d started.\n", num, space, num);
    write(STDOUT_FILENO, buff, strlen(buff));
    while (1) {
        Delay();
        ready_to_eat();
        Delay();
        finish_eating();
    }
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    sprintf(buff, "Mother eagle started.\n");
    write(STDOUT_FILENO, buff, strlen(buff));
    for (int i = 1; i <= feed; i ++) {
        goto_sleep();
        Delay();
        sprintf(buff, "Mother eagle says \"Feeding (%d)\"\n", i);
        write(STDOUT_FILENO, buff, strlen(buff));
        food_ready();
        Delay();
    }
    motherDone = true;
    while ((fullPots || eating) > 0) {
        Delay();
    }
    sprintf(buff, "Mother eagle retires after %d feedings. Game ends!!!\n", feed);
    write(STDOUT_FILENO, buff, strlen(buff));
}
