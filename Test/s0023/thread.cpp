#include <stdio.h>
#include <stdlib.h>
#include <ThreadClass.h>
#include <string.h>
#include "thread.h"
using namespace std;
BabyEagle::BabyEagle(int ThreadNum, Mutex * * FeedingPots, Mutex * SleepMutex, int PotsRemaining) {
    threadNum = ThreadNum;
    feedingPots = FeedingPots;
    sleepMutex = SleepMutex;
    potsRemaining = PotsRemaining;
}

MotherEagle::MotherEagle(int Feedings, Mutex * * FeedingPots, Mutex * SleepMutex, int PotsRemaining) {
    feedings = Feedings;
    feedingPots = FeedingPots;
    sleepMutex = SleepMutex;
    potsRemaining = PotsRemaining;
    lastBabyEagle = 0;
    feedingsDone = 0;
}

void BabyEagle::ready_to_eat(char * prefixStr) {
    char buffer[100];
    sprintf(buffer, "%s is ready to eat!\n", prefixStr);
    write(1, buffer, strlen(buffer));
    bool canEat = false;
    for (int i = 0; i < potsRemaining; i ++) {
        if (! feedingPots[i]->IsLocked()) {
            canEat = true;
            feedingPots[i]->Lock();
        }
    }
    if (! canEat && sleepMutex->IsLocked()) {
        sleepMutex->Unlock();
        sprintf(buffer, "%s sees all feeding pots are empty and wakes up the mother.\n", prefixStr);
        write(1, buffer, strlen(buffer));
    }
}

void BabyEagle::finish_eating(char * prefixStr) {
    char buffer[100];
    sprintf(buffer, "%s finishes eating.\n", prefixStr);
    write(1, buffer, strlen(buffer));
}

void BabyEagle::ThreadFunc() {
    char buffer[100];
    char prefixStr[100];
    for (int i = 0; i < threadNum; i ++) {
        sprintf(prefixStr + strlen(prefixStr), " ");
    }
    sprintf(prefixStr + strlen(prefixStr), "Baby eagle %d", threadNum);
    sprintf(buffer, "%s started.\n", prefixStr);
    write(1, buffer, strlen(buffer));
    Thread::ThreadFunc();
    while (1) {
        Delay();
        ready_to_eat(prefixStr);
        Delay();
        finish_eating(prefixStr);
    }
    Exit();
}

void MotherEagle::goto_sleep() {
    char buffer[100];
    sprintf(buffer, "Mother eagle takes a nap.\n");
    write(1, buffer, strlen(buffer));
    sleepMutex->Lock();
}

void MotherEagle::food_ready(int potsNum) {
    char buffer[100];
    feedingsDone ++;
    sprintf(buffer, "Mother eagle says \"Feeding (%d)\"\n", feedingsDone);
    write(1, buffer, strlen(buffer));
    for (int i = 0; i < potsNum; i ++) {
        feedingPots[i]->Unlock();
    }
    feedings --;
}

void MotherEagle::ThreadFunc() {
    char buffer[100];
    int potsNum = potsRemaining;
    sprintf(buffer, "Mother eagle started.\n");
    write(1, buffer, strlen(buffer));
    Thread::ThreadFunc();
    while (feedings > 0) {
        goto_sleep();
        sprintf(buffer, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", lastBabyEagle);
        write(1, buffer, strlen(buffer));
        Delay();
        food_ready(potsNum);
        Delay();
    }
    sprintf(buffer, "Mother eagle retires after serving %d feedings. Game is over!!!", feedingsDone);
    write(1, buffer, strlen(buffer));
    Exit();
}
