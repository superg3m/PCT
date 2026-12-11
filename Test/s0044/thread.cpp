#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "thread.h"
#include <climits>
Semaphore * potLock = NULL;
Semaphore * availablePots = NULL;
Semaphore * motherSleep = NULL;
Semaphore * motherFeeding = NULL;
Semaphore * wakeLock = NULL;
Semaphore * printLock = NULL;
int emptyPotCount = 0;
int feedingCount = 0;
int totalFeedings = 0;
bool motherRetired = false;
bool motherAwake = false;
bool * potStatus = NULL;
bool * potInUse = NULL;
void syncPrint(const std::string & msg, int indent = 0) {
    printLock->Wait();
    for (int i = 0; i < indent; i ++) {
        std::cout << " ";
    }
    std::cout << msg << std::endl;
    printLock->Signal();
}

BabyEagle::BabyEagle(int id, int num_pots) {
    eagleId = id;
    numPots = num_pots;
}

void BabyEagle::ThreadFunc() {
    syncPrint("Baby eagle " + std::to_string(eagleId) + " started.", eagleId);
    while (true) {
        potLock->Wait();
        if (motherRetired && emptyPotCount >= numPots) {
            potLock->Signal();
            break;
        }
        potLock->Signal();
        Delay();
        int pot = ready_to_eat();
        if (pot >= 0) {
            Delay();
            finish_eating(pot);
        }
        Delay();
    }
}

int BabyEagle::ready_to_eat() {
    syncPrint("Baby eagle " + std::to_string(eagleId) + " is ready to eat.", eagleId);
    potLock->Wait();
    bool should_retire =(motherRetired && emptyPotCount >= numPots);
    potLock->Signal();
    if (should_retire) {
        return - 1;
    }
    availablePots->Wait();
    potLock->Wait();
    if (motherRetired && emptyPotCount >= numPots) {
        potLock->Signal();
        availablePots->Signal();
        return - 1;
    }
    int assigned_pot = - 1;
    if (emptyPotCount == numPots && ! motherRetired) {
        if (! motherAwake) {
            motherAwake = true;
            syncPrint("Baby eagle " + std::to_string(eagleId) + " sees all feeding pots are empty and wakes up the mother.", eagleId);
            potLock->Signal();
            motherSleep->Signal();
            motherFeeding->Wait();
            potLock->Wait();
        }
    }
    for (int i = 0; i < numPots && assigned_pot == - 1; i ++) {
        if (! potInUse[i] && potStatus[i]) {
            assigned_pot = i;
            potInUse[i] = true;
            potStatus[i] = false;
            emptyPotCount ++;
        }
    }
    if (assigned_pot == - 1) {
        potLock->Signal();
        availablePots->Signal();
        return - 1;
    }
    potLock->Signal();
    syncPrint("Baby eagle " + std::to_string(eagleId) + " is eating using feeding pot " + std::to_string(assigned_pot + 1) + ".", eagleId);
    return assigned_pot;
}

void BabyEagle::finish_eating(int pot) {
    syncPrint("Baby eagle " + std::to_string(eagleId) + " finishes eating.", eagleId);
    potLock->Wait();
    potInUse[pot] = false;
    potLock->Signal();
    availablePots->Signal();
}

MotherEagle::MotherEagle(int num_pots, int num_feedings) {
    numPots = num_pots;
    numFeedings = num_feedings;
}

void MotherEagle::ThreadFunc() {
    syncPrint("Mother eagle started.", 0);
    while (feedingCount < numFeedings) {
        goto_sleep();
        Delay();
        food_ready();
        Delay();
    }
    potLock->Wait();
    motherRetired = true;
    potLock->Signal();
    while (true) {
        potLock->Wait();
        bool can_retire =(emptyPotCount == numPots);
        if (can_retire) {
            for (int i = 0; i < numPots; i ++) {
                if (potInUse[i]) {
                    can_retire = false;
                    break;
                }
            }
        }
        if (can_retire) {
            potLock->Signal();
            break;
        }
        potLock->Signal();
        Delay();
    }
    for (int i = 0; i < numPots; i ++) {
        motherFeeding->Signal();
        availablePots->Signal();
    }
    syncPrint("Mother eagle retires after serving " + std::to_string(numFeedings) + " feedings. Game is over!!!", 0);
}

void MotherEagle::goto_sleep() {
    syncPrint("Mother eagle takes a nap.", 0);
    motherAwake = false;
    motherSleep->Wait();
    syncPrint("Mother eagle is awoke and starts preparing food.", 0);
}

void MotherEagle::food_ready() {
    potLock->Wait();
    for (int i = 0; i < numPots; i ++) {
        if (! potInUse[i]) {
            potStatus[i] = true;
            emptyPotCount --;
        }
    }
    feedingCount ++;
    syncPrint("Mother eagle says \"Feeding (" + std::to_string(feedingCount) + ")\"", 0);
    potLock->Signal();
    motherFeeding->Signal();
}
