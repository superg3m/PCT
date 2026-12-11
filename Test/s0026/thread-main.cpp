#include <cstring>
#include <cstdio>
#include <cmath>
#include <iostream>
#include <algorithm>
#include <ThreadClass.h>
#include "thread.h"
int * feedingPots;
Mutex * * feedingPotsLock;
Semaphore * motherNap = new Semaphore("nap", 0);
Semaphore * babyAlerted = new Semaphore("babyAlert", 0);
int babyAlertedNum = 0;
Semaphore * eat;
Semaphore * doneEating;
Semaphore * lastFeeding = new Semaphore("lastFeeding", 0);
int motherRetired = 0;
int fullPots;
Mutex * fullPotsLock = new Mutex();
Semaphore * motherLock = new Semaphore("motherLock", 1);
int m, n, t;
int main(int argc, char * argv[]) {
    char buf[200];
    m = atoi(argv[1]);
    if (m == 0) m = 10;
    n = atoi(argv[2]);
    if (n == 0) n = 10;
    t = atoi(argv[3]);
    if (t == 0) t = 10;
    eat = new Semaphore("eat", 1);
    doneEating = new Semaphore("doneEating", m);
    fullPots = 0;
    feedingPots = new int[m];
    feedingPotsLock = new Mutex *[m];
    for (int i = 0; i < m; i ++) {
        feedingPots[i] = 0;
        feedingPotsLock[i] = new Mutex();
    }
    sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", n, m, t);
    write(1, buf, strlen(buf));
    sprintf(buf, "MAIN: Game starts!!!!!\n", n);
    write(1, buf, strlen(buf));
    MotherEagle * motherEagleThread = new MotherEagle(t);
    BabyEagle * babyEagleThreads[n];
    motherEagleThread->Begin();
    for (int i = 0; i < n; i ++) {
        babyEagleThreads[i] = new BabyEagle(i + 1);
        babyEagleThreads[i]->Begin();
    }
    motherEagleThread->Join();
    for (int i = 0; i < m; i ++) {
        delete feedingPotsLock[i];
    }
    delete[] feedingPots;
    delete[] feedingPotsLock;
    delete eat;
    delete motherNap;
    delete babyAlerted;
    delete doneEating;
    delete lastFeeding;
    delete motherLock;
    delete fullPotsLock;
    exit(0);
}
