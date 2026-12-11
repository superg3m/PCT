#include "thread.h"
#include <ThreadClass.h>
#include <iostream>
#include <cmath>
#include <stdio.h>
#include <iomanip>
using namespace std;
Semaphore potAccess("potAccess", 1);
Semaphore motherWake("motherWake", 0);
Semaphore motherFilling("motherFilling", 0);
Mutex potsEmpty("potsEmpty");
Mutex pots[20];
Mutex printMutex("printMutex");
int feedingPots[20] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
char babyEagleBuf[20][256];
char motherEagleBuf[256];
int emptyPots = 20;
int mealCount = 0;
bool allMealsDone = false;
babyEagle::babyEagle(int id) :eagleNum(id) {
}

motherEagle::motherEagle() {
}

void goToSleep() {
    motherWake.Wait();
}

void foodReady() {
    emptyPots = 0;
    mealCount ++;
    printMutex.Lock();
    sprintf(motherEagleBuf, "Mother eagle says \"Feeding (%d)\"\n", mealCount);
    printMutex.Unlock();
    std::cout << motherEagleBuf;
    motherFilling.Signal();
}

void babyEagle::readyToEat() {
    potAccess.Wait();
    if (allMealsDone == true && emptyPots == m) {
        potAccess.Signal();
        Exit();
    }
    potsEmpty.Lock();
    if (emptyPots >= m) {
        if (allMealsDone == true) {
            potsEmpty.Unlock();
            potAccess.Signal();
            Exit();
        }
        sprintf(babyEagleBuf[eagleNum - 1], "Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", eagleNum);
        std::cout << std::string(eagleNum, ' ') << babyEagleBuf[eagleNum - 1];
        motherWake.Signal();
        printMutex.Lock();
        sprintf(motherEagleBuf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", eagleNum);
        std::cout << motherEagleBuf;
        printMutex.Unlock();
        motherFilling.Wait();
    }
    potsEmpty.Unlock();
}

void babyEagle::finishEating() {
    emptyPots ++;
    potAccess.Signal();
}

void babyEagle::ThreadFunc() {
    while (1) {
        for (int i = 0; i < rand() % 100; i ++) {
            Delay();
        }
        readyToEat();
        if (allMealsDone == true && emptyPots >= m) {
            Exit();
        }
        printMutex.Lock();
        sprintf(babyEagleBuf[eagleNum - 1], "Baby eagle %d is ready to eat.\n", eagleNum);
        std::cout << std::string(eagleNum, ' ') << babyEagleBuf[eagleNum - 1];
        printMutex.Unlock();
        for (int i = 0; i < m; i ++) {
            pots[i].Lock();
            if (feedingPots[i] == 1 && emptyPots < m) {
                feedingPots[i] = 0;
                printMutex.Lock();
                sprintf(babyEagleBuf[eagleNum - 1], "Baby eagle %d is eating using pot %d.\n", eagleNum, i + 1);
                std::cout << std::string(eagleNum, ' ') << babyEagleBuf[eagleNum - 1];
                printMutex.Unlock();
                pots[i].Unlock();
                break;
            } else {
                pots[i].Unlock();
            }
        }
        finishEating();
        for (int i = 0; i < rand() % 100; i ++) {
            Delay();
        }
        if (allMealsDone == true && emptyPots >= m) {
            Exit();
        }
    }
}

void motherEagle::ThreadFunc() {
    while (mealCount < t) {
        printMutex.Lock();
        sprintf(motherEagleBuf, "Mother eagle takes a nap.\n");
        std::cout << motherEagleBuf;
        printMutex.Unlock();
        goToSleep();
        for (int i = 0; i < rand() % 100; i ++) {
            Delay();
        }
        for (int i = 0; i < m; i ++) {
            pots[i].Lock();
            feedingPots[i] = 1;
            pots[i].Unlock();
            potAccess.Signal();
        }
        foodReady();
    }
    allMealsDone = true;
    while (emptyPots < m) {
        Delay();
    }
    printMutex.Lock();
    sprintf(motherEagleBuf, "Mother eagle retires after serving %d feedings. Game ends!\n", mealCount);
    std::cout << motherEagleBuf;
    printMutex.Unlock();
    Exit();
}
