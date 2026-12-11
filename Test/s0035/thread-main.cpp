#include "thread.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int potCount = 0;
int feedPots = 10;
int babyEag = 10;
int feedings = 10;
Semaphore * PotMutex = nullptr;
Semaphore * PotsAvailable = nullptr;
Semaphore * WakeMom = nullptr;
Semaphore * BabyExit = nullptr;
char momDone = 0;
void printWrap(char buf[100]) {
    write(1, buf, strlen(buf));
}

int main(int argc, char * argv[]) {
    char buf[100];
    if (argc == 4) {
        if (atoi(argv[1]) != 0) {
            feedPots = atoi(argv[1]);
        }
        if (atoi(argv[2]) != 0) {
            babyEag = atoi(argv[2]);
        }
        if (atoi(argv[3]) != 0) {
            feedings = atoi(argv[3]);
        }
    } else {
        sprintf(buf, "Invalid arguments passed in.");
        printWrap(buf);
        return 1;
    }
    if (!(0 < feedPots && feedPots <= babyEag && babyEag <= 20 && feedings > 0)) {
        sprintf(buf, "Invalid arguments. Ensure 0 < m <= n <= 20 and t > 0.\n");
        printWrap(buf);
        return 1;
    }
    potCount = 0;
    momDone = 0;
    PotMutex = new Semaphore("", 1);
    PotsAvailable = new Semaphore("", 0);
    WakeMom = new Semaphore("", 0);
    BabyExit = new Semaphore("", 0);
    sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", babyEag, feedPots, feedings);
    printWrap(buf);
    sprintf(buf, "MAIN: Game starts!!!!!\n");
    printWrap(buf);
    MotherEagle momEagle(feedings);
    momEagle.Begin();
    BabyEagle * babyEagles[babyEag + 1];
    for (int m = 1; m <= babyEag; m ++) {
        babyEagles[m] = new BabyEagle(m);
        babyEagles[m]->Begin();
    }
    for (int m = 1; m <= babyEag; m ++) {
        babyEagles[m]->Join();
        delete babyEagles[m];
    }
    momEagle.Join();
    delete PotMutex;
    delete PotsAvailable;
    delete WakeMom;
    delete BabyExit;
    return 0;
}
