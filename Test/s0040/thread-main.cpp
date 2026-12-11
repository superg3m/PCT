#include <iostream>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "thread.h"
int baby;
int feedings;
int feed_pot_count;
int pot_count;
Semaphore * Eat;
Semaphore * Hungry;
Semaphore * Pot;
Semaphore * Wakeup;
using namespace std;
int main(int argc, char * argv[]) {
    char buffer[100];
    feed_pot_count = 10;
    baby = 10;
    feedings = 10;
    if (atoi(argv[1]) != 0) {
        feed_pot_count = atoi(argv[1]);
    }
    if (atoi(argv[2]) >= feed_pot_count && atoi(argv[2]) <= 20) {
        baby = atoi(argv[2]);
    } else {
        sprintf(buffer, "Number of baby eagles exceeds number of feedings pots!");
        write(1, buffer, strlen(buffer));
    }
    if (atoi(argv[3]) != 0) {
        feedings = atoi(argv[3]);
    }
    mother_done = 0;
    pot_count = 0;
    Eat = new Semaphore("", feed_pot_count);
    Hungry = new Semaphore("", 0);
    Pot = new Semaphore("", 1);
    Wakeup = new Semaphore("", 1);
    sprintf(buffer, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", baby, feed_pot_count, feedings);
    write(1, buffer, strlen(buffer));
    sprintf(buffer, "MAIN: Game starts!!!!!\n");
    write(1, buffer, strlen(buffer));
    BabyEagleThread * baby_eagles[baby];
    for (int i = 1; i <= baby; i ++) {
        baby_eagles[i] = new BabyEagleThread(i);
        baby_eagles[i]->Begin();
    }
    MotherEagleThread mother_eagle(feedings);
    mother_eagle.Begin();
    mother_eagle.Join();
    for (int i = 1; i <= baby; i ++) {
        baby_eagles[i]->Join();
    }
    return 0;
}
