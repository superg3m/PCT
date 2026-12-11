#include "thread.h"
#include <ThreadClass.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
void goto_sleep();
void prepare_food();
void food_ready();
int ready_to_eat(int num);
int finish_eating(int num, int bowl);
void free_eagles();
void wait_for_bowls();
int wake_up_mother(int num);
int bowlCount;
int feedingsToExecute;
int eagleCount;
int count = 0;
int signaler = 0;
int waitingEagles = 0;
int waitingToNotify = 0;
int bowlDupe = bowlCount;
Mutex bowlLock;
Semaphore sleeping("Sleeping", 0);
Semaphore waitForSleep("waitForSleep", 0);
Semaphore waiting("waiting", 0);
eagle::eagle(int num) : eagleNum(num) {
};
mother::mother() {
};
void eagle::ThreadFunc() {
    Thread::ThreadFunc();
    char writeBuf[100];
    char leadingSpaces[21];
    memset(leadingSpaces, ' ', eagleNum);
    leadingSpaces[eagleNum] = '\0';
    memset(writeBuf, 0, sizeof(writeBuf));
    sprintf(writeBuf, "%sBaby eagle %d started.\n", leadingSpaces, eagleNum);
    write(1, writeBuf, strlen(writeBuf));
    while (1) {
        Delay();
        int bowlFound = ready_to_eat(eagleNum);
        Delay();
        if (finish_eating(eagleNum, bowlFound) == - 1) break;
    }
    Exit();
};
void mother::ThreadFunc() {
    Thread::ThreadFunc();
    char writeBuf[64];
    sprintf(writeBuf, "Mother eagle started\n");
    write(1, writeBuf, strlen(writeBuf));
    while (count < feedingsToExecute) {
        goto_sleep();
        Delay();
        food_ready();
        Delay();
    }
    Exit();
};
int finish_eating(int num, int bowl) {
    if (bowl >= 0) {
        char writeBuf[64];
        char leadingSpaces[21];
        memset(leadingSpaces, ' ', num);
        leadingSpaces[num] = '\0';
        bowls[bowl] = 0;
        sprintf(writeBuf, "%sBaby eagle %d finishes eating.\n", leadingSpaces, num);
        write(1, writeBuf, strlen(writeBuf));
        eaglesDone->Signal();
    } else {
        switch (bowl) {
            case(- 2): return - 1;
            case(- 3): break;
        }
    }
    return 0;
}

int search_bowls(int num) {
    char writeBuf[128];
    char leadingSpaces[21];
    memset(leadingSpaces, ' ', num);
    leadingSpaces[num] = '\0';
    sprintf(writeBuf, "%sBaby eagle %d is ready to eat.\n", leadingSpaces, num);
    int returnCode = - 3;
    while (returnCode == - 3) {
        bowlLock.Lock();
        for (int i = 0; i < bowlCount; i ++) {
            if (bowls[i] == 1) {
                bowls[i] = 2;
                bowlLock.Unlock();
                write(1, writeBuf, strlen(writeBuf));
                return i;
            }
        }
        if (feedingsToExecute != count && waitingToNotify == 0) {
            waitingToNotify = 1;
            bowlLock.Unlock();
            for (int i = 0; i < bowlCount; i ++) {
                eaglesDone->Wait();
            }
            bowlLock.Lock();
            waitingEagles ++;
            wake_up_mother(num);
            waiting.Wait();
            continue;
        } else if (feedingsToExecute == count) {
            returnCode = - 2;
            break;
        } else {
            waitingEagles ++;
            bowlLock.Unlock();
            waiting.Wait();
            continue;
        }
    }
    bowlLock.Unlock();
    return returnCode;
}

int wake_up_mother(int num) {
    char writeBuf[128];
    char leadingSpaces[21];
    memset(leadingSpaces, ' ', num);
    leadingSpaces[num] = '\0';
    waitingToNotify = 0;
    waitForSleep.Wait();
    sprintf(writeBuf, "%sBaby eagle %d sees all feeding pots are empty and wakes up the " "mother.\n", leadingSpaces, num);
    write(1, writeBuf, strlen(writeBuf));
    signaler = num;
    sleeping.Signal();
    return - 1;
}

int ready_to_eat(int num) {
    char writeBuf[128];
    char leadingSpaces[21];
    memset(leadingSpaces, ' ', num);
    leadingSpaces[num] = '\0';
    int bowlObtained = search_bowls(num);
    if (bowlObtained >= 0) {
        sprintf(writeBuf, "%sBaby eagle %d is eating using feeding pot %d.\n", leadingSpaces, num, bowlObtained + 1);
        write(1, writeBuf, strlen(writeBuf));
    }
    return bowlObtained;
}

void goto_sleep() {
    char buf[32];
    sprintf(buf, "Mother eagle takes a nap.\n");
    write(1, buf, strlen(buf));
    waitForSleep.Signal();
    sleeping.Wait();
}

void prepare_food() {
    char writeBuf[100];
    sprintf(writeBuf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", signaler);
    write(1, writeBuf, strlen(writeBuf));
    for (int i = 0; i < bowlCount; i ++) {
        bowls[i] = 1;
    }
}

void food_ready() {
    prepare_food();
    char writeBuf[64];
    sprintf(writeBuf, "Mother eagle says \"Feeding (%d)\".\n", ++ count);
    write(1, writeBuf, strlen(writeBuf));
    free_eagles();
    bowlLock.Unlock();
    if (count == feedingsToExecute) {
        wait_for_bowls();
        sprintf(writeBuf, "Mother eagle retires after %d feedings. Game ends!!!\n", count);
        write(1, writeBuf, strlen(writeBuf));
    }
}

void wait_for_bowls() {
    for (int i = 0; i < bowlCount; i ++) {
        eaglesDone->Wait();
    }
}

void free_eagles() {
    for (int i = 0; i < waitingEagles; i ++) {
        waiting.Signal();
    }
    waitingEagles = 0;
}
