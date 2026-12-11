#include <ThreadClass.h>
#include "thread.h"
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <string.h>
#include <stdbool.h>
int numPots = 10;
int numBabies = 10;
int retireCount = 10;
int fullpots = 0;
int numFeedings;
int babyDone;
char outBuf[256];
Semaphore * MomAwake;
Semaphore * GettingPot;
Semaphore * OccupiedPots;
Semaphore * waiting;
Semaphore * GameOver;
Semaphore * foodCheck;
Semaphore * potFilling;
bool retired = false;
using namespace std;
int main(int argc, char * argv[]) {
    if (argc > 1 && atoi(argv[1]) != 0) {
        numPots = atoi(argv[1]);
    }
    if (argc > 2 && atoi(argv[2]) != 0) {
        numBabies = atoi(argv[2]);
    }
    if (argc > 3 && atoi(argv[3]) != 0) {
        retireCount = atoi(argv[3]);
    }
    babyDone = numBabies;
    MomAwake = new Semaphore("", 0);
    GettingPot = new Semaphore("", 1);
    OccupiedPots = new Semaphore("", numPots);
    waiting = new Semaphore("", 0);
    GameOver = new Semaphore("", 0);
    foodCheck = new Semaphore("", 1);
    potFilling = new Semaphore("", 0);
    snprintf(outBuf, 256, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", numBabies, numPots, retireCount);
    write(1, outBuf, strlen(outBuf));
    snprintf(outBuf, 256, "MAIN: Game starts!!!!!\n");
    write(1, outBuf, strlen(outBuf));
    MotherEagle momEagle(retireCount);
    momEagle.Begin();
    BabyEagle * babyList[numBabies];
    for (int i = 1; i <= numBabies; i ++) {
        babyList[i] = new BabyEagle(i);
        babyList[i]->Begin();
    }
    momEagle.Join();
    for (int i = 1; i <= numBabies; i ++) {
        babyList[i]->Join();
    }
    return 0;
}
