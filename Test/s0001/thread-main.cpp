#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <iostream>
#include <math.h>
#include "thread.h"
#include <ThreadClass.h>
int pots;
int potNum;
Semaphore * wake;
Semaphore * potMutex;
Semaphore * ready;
Semaphore * sleeping;
Semaphore * emp;
Semaphore * mutex;
int main(int argc, char * argv[]) {
    char buf[100];
    pots = 10;
    int eagles = 10;
    int feedings = 10;
    if (atoi(argv[1]) != 0) {
        pots = atoi(argv[1]);
    }
    if (atoi(argv[2]) != 0) {
        eagles = atoi(argv[2]);
    }
    if (atoi(argv[3]) != 0) {
        feedings = atoi(argv[3]);
    }
    sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", eagles, pots, feedings);
    write(1, buf, strlen(buf));
    sprintf(buf, "MAIN: Game starts!\n");
    write(1, buf, strlen(buf));
    potNum = 0;
    done = 0;
    emptPots = pots;
    wake = new Semaphore("Wake", 0);
    potMutex = new Semaphore("GetPot", 1);
    ready = new Semaphore("Ready", 0);
    sleeping = new Semaphore("Sleeping", 0);
    emp = new Semaphore("Empty", 1);
    mutex = new Semaphore("Mutex", 1);
    MotherEagle * mom = new MotherEagle(feedings);
    mom->Begin();
    BabyEagle * babies[eagles];
    for (int i = 0; i < eagles; i ++) {
        babies[i] = new BabyEagle(i + 1);
        babies[i]->Begin();
    }
    for (int i = 0; i < eagles; i ++) {
        babies[i]->Join();
    }
    mom->Join();
    return 0;
}
