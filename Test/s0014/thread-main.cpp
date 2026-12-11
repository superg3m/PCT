#include <iostream>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "thread.h"
int Available_Pots;
int feedPots;
int babyEag;
int feedings;
int Done;
Semaphore * Queue;
Semaphore * Wake_Mom;
Semaphore * Pot_Empty;
Semaphore * Get_Pot;
Semaphore * Mom_Asleep;
Semaphore * Timeout;
int main(int argc, char * argv[]) {
    char buf[100];
    int m = 0;
    babyEag = 10;
    feedPots = 10;
    feedings = 10;
    if (atoi(argv[2]) != 0) {
        babyEag = atoi(argv[2]);
    }
    if (atoi(argv[1]) != 0) {
        feedPots = atoi(argv[1]);
    }
    if (atoi(argv[3]) != 0) {
        feedings = atoi(argv[3]);
    }
    Done = 0;
    Available_Pots = 0;
    Wake_Mom = new Semaphore("", 1);
    Get_Pot = new Semaphore("", 1);
    Queue = new Semaphore("", 0);
    Mom_Asleep = new Semaphore("", 0);
    Timeout = new Semaphore("", 0);
    Pot_Empty = new Semaphore("", feedPots);
    sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots" ", and %d feedings.\n", babyEag, feedPots, feedings);
    write(1, buf, strlen(buf));
    sprintf(buf, "MAIN: Game starts!!!!!\n");
    write(1, buf, strlen(buf));
    MotherEagle MotherEagle_Thread(feedings, babyEag);
    MotherEagle_Thread.Begin();
    BabyEagle * BabyEagle_Thread[babyEag];
    for (m = 1; m <= babyEag; m ++) {
        BabyEagle_Thread[m] = new BabyEagle(m);
        BabyEagle_Thread[m]->Begin();
    }
    MotherEagle_Thread.Join();
    for (m = 1; m <= babyEag; m ++) {
        BabyEagle_Thread[m]->Join();
    }
    return 0;
}
