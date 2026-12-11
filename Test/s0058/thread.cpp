#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include "thread.h"
#include <cstring>
#include <math.h>
extern int myNameIs = 0;
extern int feedingPotsReady = 0;
extern Semaphore wakeUpMom("blah", 0);
extern Semaphore foodReady("bo", 0);
extern Semaphore mutex("meh", 1);
thread::thread(int i, int p, int f) : name(i), feedingPots(p), feedings(f) {
}

void ready_to_eat(char buf[], char space[], int name) {
    sprintf(buf, "%sBaby eagle %d is ready to eat!\n", space, name);
    write(1, buf, strlen(buf));
    mutex.Wait();
    if (feedingPotsReady == 0) {
        sprintf(buf, "%sBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", space, name);
        write(1, buf, strlen(buf));
        myNameIs = name;
        wakeUpMom.Signal();
        foodReady.Wait();
    }
    sprintf(buf, "%sBaby eagle %d is eating using feeding pot %d\n", space, name, feedingPotsReady);
    write(1, buf, strlen(buf));
    feedingPotsReady --;
    mutex.Signal();
    return;
}

void finish_eating(char buf[], char space[], int name) {
    sprintf(buf, "%sBaby eagle %d has finised eating.\n", space, name);
    write(1, buf, strlen(buf));
    return;
}

bool goto_sleep(char buf[], int i, int feedings) {
    sprintf(buf, "Mother eagle takes a nap.\n");
    write(1, buf, strlen(buf));
    wakeUpMom.Wait();
    if (i == feedings + 1) {
        return true;
    }
    sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", myNameIs);
    write(1, buf, strlen(buf));
    return false;
}

void food_ready(char buf[], int feeding, int numPots) {
    sprintf(buf, "Mother eagle says feeding #%d\n", feeding);
    write(1, buf, strlen(buf));
    feedingPotsReady = numPots;
    foodReady.Signal();
    return;
}

void thread::ThreadFunc() {
    char buf[100];
    char space[20] = "";
    Thread::ThreadFunc();
    if (name > 0) {
        for (int s = 0; s < name; s ++) {
            strcat(space, " ");
        }
        sprintf(buf, "%sBaby eagle %d started.\n", space, name);
        write(1, buf, strlen(buf));
        for (;;) {
            Delay();
            ready_to_eat(buf, space, name);
            Delay();
            finish_eating(buf, space, name);
        }
    } else {
        sprintf(buf, "Mother eagle started.\n");
        write(1, buf, strlen(buf));
        int i = 1;
        for (;;) {
            if (goto_sleep(buf, i, feedings)) break;
            Delay();
            food_ready(buf, i ++, feedingPots);
            Delay();
        }
        for (int j = 0; j < 10; j ++) Delay();
        sprintf(buf, "Mother eagle eagle retires after serving %d feedings. Game is over now!\n", feedings);
        write(1, buf, strlen(buf));
        exit(0);
    }
    Exit();
}
