#include "thread.h"
#include <iostream>
Mutex ThreadGlobals::printMutex;
Semaphore * * ThreadGlobals::feedingPots = nullptr;
Semaphore ThreadGlobals::motherSleep("motherSleep", 0);
Semaphore ThreadGlobals::foodReady("foodReady", 0);
Mutex ThreadGlobals::wakeupMutex;
Mutex ThreadGlobals::potCountMutex;
int ThreadGlobals::availablePots = 0;
bool * ThreadGlobals::potStatus = nullptr;
int ThreadGlobals::feedingCount = 0;
bool ThreadGlobals::motherRetired = false;
int ThreadGlobals::numPots = 0;
BabyEagle::BabyEagle(int id, int m, int t) : eagleId(id), numPots(m), maxFeedings(t) {
}

BabyEagle::~ BabyEagle() {
}

int BabyEagle::ready_to_eat() {
    ThreadGlobals::printMutex.Lock();
    for (int i = 0; i < eagleId; i ++) std::cout << " ";
    std::cout << "Baby eagle " << eagleId << " is ready to eat." << std::endl;
    ThreadGlobals::printMutex.Unlock();
    bool allEmpty = true;
    ThreadGlobals::potCountMutex.Lock();
    for (int i = 0; i < ThreadGlobals::numPots; i ++) {
        if (ThreadGlobals::potStatus[i]) {
            allEmpty = false;
            break;
        }
    }
    ThreadGlobals::potCountMutex.Unlock();
    if (allEmpty && ! ThreadGlobals::motherRetired) {
        ThreadGlobals::wakeupMutex.Lock();
        bool stillEmpty = true;
        ThreadGlobals::potCountMutex.Lock();
        for (int i = 0; i < ThreadGlobals::numPots; i ++) {
            if (ThreadGlobals::potStatus[i]) {
                stillEmpty = false;
                break;
            }
        }
        ThreadGlobals::potCountMutex.Unlock();
        if (stillEmpty) {
            ThreadGlobals::printMutex.Lock();
            for (int i = 0; i < eagleId; i ++) std::cout << " ";
            std::cout << "Baby eagle " << eagleId << " sees all feeding pots are empty and wakes up the mother." << std::endl;
            ThreadGlobals::printMutex.Unlock();
            ThreadGlobals::motherSleep.Signal();
        }
        ThreadGlobals::wakeupMutex.Unlock();
    }
    if (! ThreadGlobals::motherRetired) {
        ThreadGlobals::foodReady.Wait();
    }
    int potId = - 1;
    if (! ThreadGlobals::motherRetired) {
        ThreadGlobals::potCountMutex.Lock();
        for (int i = 0; i < ThreadGlobals::numPots; i ++) {
            if (ThreadGlobals::potStatus[i]) {
                ThreadGlobals::potStatus[i] = false;
                potId = i;
                break;
            }
        }
        ThreadGlobals::potCountMutex.Unlock();
        if (potId >= 0) {
            ThreadGlobals::feedingPots[potId]->Wait();
            ThreadGlobals::printMutex.Lock();
            for (int i = 0; i < eagleId; i ++) std::cout << " ";
            std::cout << "Baby eagle " << eagleId << " is eating using feeding pot " << potId + 1 << "." << std::endl;
            ThreadGlobals::printMutex.Unlock();
        }
        ThreadGlobals::foodReady.Signal();
    }
    return potId;
}

void BabyEagle::finish_eating(int potId) {
    if (potId >= 0) {
        ThreadGlobals::printMutex.Lock();
        for (int i = 0; i < eagleId; i ++) std::cout << " ";
        std::cout << "Baby eagle " << eagleId << " finishes eating." << std::endl;
        ThreadGlobals::printMutex.Unlock();
        ThreadGlobals::feedingPots[potId]->Signal();
    }
}

void BabyEagle::ThreadFunc() {
    ThreadGlobals::printMutex.Lock();
    for (int i = 0; i < eagleId; i ++) std::cout << " ";
    std::cout << "Baby eagle " << eagleId << " started." << std::endl;
    ThreadGlobals::printMutex.Unlock();
    while (! ThreadGlobals::motherRetired) {
        Delay();
        int potId = ready_to_eat();
        if (potId >= 0) {
            Delay();
            finish_eating(potId);
        }
        Delay();
    }
}

MotherEagle::MotherEagle(int m, int t) : numPots(m), maxFeedings(t) {
}

MotherEagle::~ MotherEagle() {
}

void MotherEagle::goto_sleep() {
    ThreadGlobals::printMutex.Lock();
    std::cout << "Mother eagle takes a nap." << std::endl;
    ThreadGlobals::printMutex.Unlock();
    ThreadGlobals::motherSleep.Wait();
    ThreadGlobals::printMutex.Lock();
    std::cout << "Mother eagle is awoke by a baby eagle and starts preparing food." << std::endl;
    ThreadGlobals::printMutex.Unlock();
}

void MotherEagle::food_ready() {
    ThreadGlobals::feedingCount ++;
    ThreadGlobals::potCountMutex.Lock();
    for (int i = 0; i < ThreadGlobals::numPots; i ++) {
        ThreadGlobals::potStatus[i] = true;
    }
    ThreadGlobals::potCountMutex.Unlock();
    ThreadGlobals::printMutex.Lock();
    std::cout << "Mother eagle says \"Feeding (" << ThreadGlobals::feedingCount << ")\"" << std::endl;
    ThreadGlobals::printMutex.Unlock();
    for (int i = 0; i < ThreadGlobals::numPots; i ++) {
        ThreadGlobals::foodReady.Signal();
    }
}

void MotherEagle::ThreadFunc() {
    ThreadGlobals::printMutex.Lock();
    std::cout << "Mother eagle started." << std::endl;
    ThreadGlobals::printMutex.Unlock();
    goto_sleep();
    while (ThreadGlobals::feedingCount < maxFeedings) {
        Delay();
        food_ready();
        Delay();
        goto_sleep();
    }
    ThreadGlobals::motherRetired = true;
    for (int i = 0; i < ThreadGlobals::numPots; i ++) {
        ThreadGlobals::foodReady.Signal();
    }
    ThreadGlobals::printMutex.Lock();
    std::cout << "Mother eagle retires after serving " << maxFeedings << " feedings. Game ends!!!" << std::endl;
    ThreadGlobals::printMutex.Unlock();
}
