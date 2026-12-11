#include <iostream>
#include <stdio.h>
#include <string.h>
#include "thread.h"
static Semaphore babyWait("babyWait", 0);
static Semaphore motherWait("motherWait", 0);
static Mutex lockDuringWakeSignal("lockDuringWakeSignal");
static Mutex lockPots("lockPots");
static int wakeUpEagleID = 0;
static int potsFilled = 0;
MotherEagle::MotherEagle(int TotalFeedings, int * FeedingPots, int PotCount, int BabyCount) : totalFeedings(TotalFeedings), feedingPots(FeedingPots), potCount(PotCount), babyCount(BabyCount) {
}

BabyEagle::BabyEagle(int Id, int * FeedingPots, int PotCount) : id(Id), feedingPots(FeedingPots), potCount(PotCount) {
}

int ready_to_eat(int id, int * feedingPots, int potCount, int hasEaten) {
    char output[200];
    if (hasEaten == 0) {
        sprintf(output, "%*sBaby eagle %d is ready to eat.\n", id, "", id);
        write(1, output, strlen(output));
    }
    for (int i = 0; i < potCount; i ++) {
        if (feedingPots[i] != 0) return 0;
    }
    lockDuringWakeSignal.Lock();
    if (wakeUpEagleID == 0 && potsFilled == 0) {
        wakeUpEagleID = id;
        motherWait.Signal();
        sprintf(output, "%*sBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", id, "", wakeUpEagleID);
        write(1, output, strlen(output));
    }
    lockDuringWakeSignal.Unlock();
    babyWait.Wait();
    return 0;
}

int finish_eating(int id, int * feedingPots, int potCount) {
    char output[200];
    for (int i = 0; i < potCount; i ++) {
        lockPots.Lock();
        if (feedingPots[i] == 1) {
            sprintf(output, "%*sBaby eagle %d eating using feeding pot %d.\n", id, "", id, i + 1);
            write(1, output, strlen(output));
            sprintf(output, "%*sBaby eagle %d finishes eating.\n", id, "", id);
            write(1, output, strlen(output));
            feedingPots[i] = 0;
            potsFilled --;
            lockPots.Unlock();
            return 0;
        }
        lockPots.Unlock();
    }
    if (wakeUpEagleID < 0) return - 1;
    lockDuringWakeSignal.Lock();
    if (wakeUpEagleID == 0 && potsFilled == 0) {
        wakeUpEagleID = id;
        motherWait.Signal();
        sprintf(output, "%*sBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", id, "", wakeUpEagleID);
        write(1, output, strlen(output));
    }
    lockDuringWakeSignal.Unlock();
    return 1;
}

void goto_sleep() {
    char output[100];
    wakeUpEagleID = 0;
    sprintf(output, "Mother eagle takes a nap.\n");
    write(1, output, strlen(output));
    motherWait.Wait();
}

void food_ready(int totalFeedings, int * feedingPots, int potCount, int babyCount, int feeding) {
    char output[100];
    sprintf(output, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", wakeUpEagleID);
    write(1, output, strlen(output));
    for (int i = 0; i < potCount; i ++) {
        feedingPots[i] = 1;
    }
    potsFilled = potCount;
    sprintf(output, "Mother eagle says \"Feeding (%d)\"\n", feeding);
    write(1, output, strlen(output));
    for (int i = 0; i < potCount; i ++) {
        babyWait.Signal();
    }
    if (feeding >= totalFeedings) {
        wakeUpEagleID = - 1;
        for (int i = 0; i < babyCount; i ++) {
            babyWait.Signal();
        }
    } while (potsFilled > 0) {
    }
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char output[100];
    sprintf(output, "Mother eagle started\n");
    write(1, output, strlen(output));
    for (int i = 0; i < totalFeedings; i ++) {
        goto_sleep();
        Delay();
        food_ready(totalFeedings, feedingPots, potCount, babyCount, i + 1);
        Delay();
    }
    wakeUpEagleID = - 1;
    Exit();
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char output[200];
    sprintf(output, "%*sBaby eagle %d started\n", id, "", id);
    write(1, output, strlen(output));
    int hasEaten = 0;
    while (1) {
        Delay();
        ready_to_eat(id, feedingPots, potCount, hasEaten);
        Delay();
        hasEaten = finish_eating(id, feedingPots, potCount);
        if (hasEaten < 0) break;
    }
    Exit();
}
