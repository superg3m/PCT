#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include "thread.h"
int feedPots;
int babyEag;
int feedings;
Semaphore * Queue;
Semaphore * WakeMom;
Semaphore * Eating;
Semaphore * GetPot;
int main(int argc, char * argv[]) {
    feedPots =(atoi(argv[1]) > 0) ? atoi(argv[1]) : 10;
    babyEag =(atoi(argv[2]) > 0) ? atoi(argv[2]) : 10;
    feedings =(atoi(argv[3]) > 0) ? atoi(argv[3]) : 10;
    Queue = new Semaphore("Queue", 1);
    WakeMom = new Semaphore("WakeMom", 0);
    Eating = new Semaphore("Eating", 0);
    GetPot = new Semaphore("GetPot", 1);
    momDone = 0;
    potCount = 0;
    char buf[100];
    sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", babyEag, feedPots, feedings);
    write(1, buf, strlen(buf));
    sprintf(buf, "MAIN: Game starts!!!!!\n");
    write(1, buf, strlen(buf));
    MotherEagle mother(feedings);
    mother.Begin();
    BabyEagle * eagles[babyEag];
    for (int i = 1; i <= babyEag; i ++) {
        eagles[i - 1] = new BabyEagle(i);
        eagles[i - 1]->Begin();
    }
    mother.Join();
    for (int i = 0; i < babyEag; i ++) {
        eagles[i]->Join();
        delete eagles[i];
    }
    return 0;
}
