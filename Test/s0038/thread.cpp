#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <iostream>
#include <iomanip>
#include "thread.h"
using namespace std;
int momIsDone;
void motherEagle::goto_sleep() {
    char buffer[256];
    sprintf(buffer, "Mother eagle takes a nap.\n");
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    motherEagleSleeping->Signal();
    wakeMotherEagle->Wait();
}

void motherEagle::food_ready() {
    fullFeedingPotCount = feedingPotCount;
    for (int i = 0; i < feedingPotCount; i ++) {
        hungryBabyEagle->Signal();
    }
}

void babyEagles::ready_to_eat() {
    char buffer[1024];
    sprintf(buffer, "%*cBaby eagle %d is ready to eat.\n", eagleNum + 1, 32, eagleNum + 1);
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    eaglesMutex->Wait();
    if ((fullFeedingPotCount == 0) &&(momIsDone == 0)) {
        for (int i = 0; i < feedingPotCount; i ++) {
            eagleEating->Wait();
        }
        motherEagleSleeping->Wait();
        sprintf(buffer, "%*cBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", eagleNum + 1, 32, eagleNum + 1);
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
        wakeMotherEagle->Signal();
        sprintf(buffer, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", eagleNum + 1);
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
    }
    hungryBabyEagle->Wait();
    if (momIsDone == 1) {
        if (fullFeedingPotCount == 0) {
            eaglesMutex->Signal();
            hungryBabyEagle->Signal();
            Exit();
        } else {
            sprintf(buffer, "%*cBaby eagle %d is eating useing feeding pot %d.\n", eagleNum + 1, 32, eagleNum + 1, fullFeedingPotCount);
            write(1, buffer, strlen(buffer));
            memset(buffer, 0, sizeof(buffer));
            fullFeedingPotCount --;
            eaglesMutex->Signal();
            hungryBabyEagle->Signal();
        }
    } else {
        sprintf(buffer, "%*cBaby eagle %d is eating useing feeding pot %d.\n", eagleNum + 1, 32, eagleNum + 1, fullFeedingPotCount);
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
        fullFeedingPotCount --;
        eaglesMutex->Signal();
    }
}

void babyEagles::finish_eating() {
    char buffer[1024];
    sprintf(buffer, "%*cBaby eagle %d finishes eating.\n", eagleNum + 1, 32, eagleNum + 1);
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    eagleEating->Signal();
    if ((momIsDone == 1) &&(fullFeedingPotCount == 0)) {
        Exit();
    }
}

babyEagles::babyEagles(int number) : eagleNum(number) {
}

void babyEagles::ThreadFunc() {
    Thread::ThreadFunc();
    char buffer[1024];
    sprintf(buffer, "%*cBaby eagle %d started.\n", eagleNum + 1, 32, eagleNum + 1);
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    int randomVal;
    while (1) {
        srand(time(NULL));
        randomVal = rand() % 5;
        for (int j = 0; j < randomVal; j ++) {
            Delay();
        }
        ready_to_eat();
        srand(time(NULL));
        randomVal = rand() % 5;
        for (int j = 0; j < randomVal; j ++) {
            Delay();
        }
        finish_eating();
    }
}

motherEagle::motherEagle(int amount) :fill(amount) {
}

void motherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buffer[1024];
    sprintf(buffer, "Mother eagle started\n");
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    int randomVal;
    momIsDone = 0;
    for (int i = 1; i <= fill; i ++) {
        goto_sleep();
        if ((i == fill)) {
            momIsDone = 1;
        }
        srand(time(NULL));
        randomVal = rand() % 5;
        for (int j = 0; j < randomVal; j ++) {
            Delay();
        }
        sprintf(buffer, "Mother eagle says \"Feeding (%d)\"\n", i);
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
        food_ready();
        while (fullFeedingPotCount > 0) {
            srand(time(NULL));
            randomVal = rand() % 5;
            for (int j = 0; j < randomVal; j ++) {
                Delay();
            }
        }
    }
    Exit();
}
