#include <stdio.h>
#include "thread.h"
#include <ThreadClass.h>
int m;
int n;
int t;
int feedingsLeft;
bool motherRetired = false;
int potsLeft = 0;
int wakingEagleID = - 1;
bool motherAwoken = false;
Semaphore motherSleep("MotherSleep", 0);
Semaphore potsAvailable("PotsAvailable", 0);
Mutex mutex("Mutex");
MotherEagle::MotherEagle(int feedings) : totalFeedings(feedings) {
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    printf("Mother eagle started.\n");
    while (true) {
        printf("Mother eagle takes a nap.\n");
        motherSleep.Wait();
        mutex.Lock();
        if (feedingsLeft <= 0) {
            motherRetired = true;
            for (int i = 0; i < n; i ++) {
                potsAvailable.Signal();
            }
            printf("Mother eagle retires after serving %d feedings. Game is over!!!\n", totalFeedings);
            fflush(stdout);
            mutex.Unlock();
            break;
        }
        printf("Mother eagle is awoke by baby eagle %d and starts preparing food.\n", wakingEagleID);
        mutex.Unlock();
        Delay();
        Delay();
        mutex.Lock();
        feedingsLeft --;
        potsLeft = m;
        printf("Mother eagle says \"Feeding (%d)\"\n", totalFeedings - feedingsLeft);
        fflush(stdout);
        motherAwoken = false;
        for (int i = 0; i < m; i ++) {
            potsAvailable.Signal();
        }
        mutex.Unlock();
    }
    Exit();
}

BabyEagle::BabyEagle(int id) : eagleID(id) {
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    printf("%*sBaby eagle %d started.\n", eagleID * 2, "", eagleID);
    printf("%*sBaby eagle %d is ready to eat!\n", eagleID * 2, "", eagleID);
    while (true) {
        mutex.Lock();
        if (motherRetired && potsLeft == 0) {
            mutex.Unlock();
            break;
        }
        if (potsLeft > 0) {
            potsLeft --;
            printf("%*sBaby eagle %d is eating using a feeding pot.\n", eagleID * 2, "", eagleID);
            mutex.Unlock();
            Delay();
            Delay();
            printf("%*sBaby eagle %d finishes eating.\n", eagleID * 2, "", eagleID);
            mutex.Lock();
            if (potsLeft == 0 && ! motherRetired && ! motherAwoken) {
                motherAwoken = true;
                wakingEagleID = eagleID;
                printf("%*sBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", eagleID * 2, "", eagleID);
                motherSleep.Signal();
            }
            mutex.Unlock();
            Delay();
        } else {
            if (! motherRetired && ! motherAwoken) {
                motherAwoken = true;
                wakingEagleID = eagleID;
                printf("%*sBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", eagleID * 2, "", eagleID);
                motherSleep.Signal();
            }
            mutex.Unlock();
            potsAvailable.Wait();
        }
    }
    Exit();
}
