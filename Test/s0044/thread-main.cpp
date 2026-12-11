#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "thread.h"
#include <cmath>
int main(int argc, char * argv[]) {
    int m;
    if (argc > 1 && atoi(argv[1]) > 0) {
        m = atoi(argv[1]);
    } else {
        m = 10;
    }
    int n;
    if (argc > 2 && atoi(argv[2]) > 0) {
        n = atoi(argv[2]);
    } else {
        n = 10;
    }
    int t;
    if (argc > 3 && atoi(argv[3]) > 0) {
        t = atoi(argv[3]);
    } else {
        t = 10;
    }
    if (m > n) {
        m = n;
    }
    potStatus = new bool[m]();
    potInUse = new bool[m]();
    emptyPotCount = m;
    totalFeedings = t;
    feedingCount = 0;
    motherRetired = false;
    motherAwake = false;
    potLock = new Semaphore("PotAccessLock", 1);
    availablePots = new Semaphore("AvailablePots", m);
    motherSleep = new Semaphore("MotherSleeping", 0);
    motherFeeding = new Semaphore("MotherFeeding", 0);
    wakeLock = new Semaphore("WakeLock", 1);
    printLock = new Semaphore("PrintLock", 1);
    printLock->Wait();
    std::cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << std::endl;
    std::cout << "MAIN: Game starts!!!!!" << std::endl;
    printLock->Signal();
    MotherEagle * mother = new MotherEagle(m, t);
    mother->Begin();
    BabyEagle * * babies = new BabyEagle *[n];
    for (int i = 0; i < n; i ++) {
        babies[i] = new BabyEagle(i + 1, m);
        babies[i]->Begin();
    }
    mother->Join();
    for (int i = 0; i < n; i ++) {
        babies[i]->Join();
        delete babies[i];
    }
    delete mother;
    delete[] babies;
    delete[] potStatus;
    delete[] potInUse;
    delete potLock;
    delete availablePots;
    delete motherSleep;
    delete motherFeeding;
    delete wakeLock;
    delete printLock;
    return 0;
}
