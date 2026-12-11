#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include "thread.h"
Semaphore * WakeUp;
Semaphore * FeedingPots;
Semaphore * SelectPot;
Semaphore * PotsFilled;
int fullPots;
int m;
int n;
int t;
int eating;
bool motherDone;
int main(int argc, char * argv[]) {
    char buff[200];
    if (atoi(argv[1]) > 0) {
        m = atoi(argv[1]);
    } else {
        m = 10;
    }
    if (atoi(argv[2]) > 0) {
        n = atoi(argv[2]);
    } else {
        n = 10;
    }
    if (atoi(argv[3]) > 0) {
        t = atoi(argv[3]);
    } else {
        t = 10;
    }
    motherDone = false;
    eating = 0;
    fullPots = 0;
    WakeUp = new Semaphore("", 0);
    FeedingPots = new Semaphore("", m);
    SelectPot = new Semaphore("", 1);
    PotsFilled = new Semaphore("", 0);
    sprintf(buff, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\nMAIN: Game starts!!!!!\n", n, m, t);
    write(STDOUT_FILENO, buff, strlen(buff));
    MotherEagle mom(t);
    mom.Begin();
    BabyEagle * babies[n];
    for (int i = 1; i <= n; i ++) {
        babies[i] = new BabyEagle(i);
        babies[i]->Begin();
    }
    mom.Join();
    return 0;
}
