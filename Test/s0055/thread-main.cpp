#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include "thread.h"
int main(int argc, char * argv[]) {
    char buf[400];
    mother * Mother;
    babyEagle * * Running;
    if (argc != 4) {
        sprintf(buf, "Incorrect number of args, provided %d when 3 are required '/./Prog4 m n t'/", argc - 1);
        write(1, buf, strlen(buf));
    }
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int t = atoi(argv[3]);
    if (m == 0) m = 10;
    if (n == 0) n = 10;
    if (t == 0) t = 10;
    sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\nMAIN: Game starts!!!!!\n", n, m, t);
    write(1, buf, strlen(buf));
    mutex = new Mutex("Mutex");
    sleepingMutex = new Mutex("SleepingMutex");
    waking = new Semaphore("Waking", 0);
    sleeping = new Semaphore("Sleeping", 0);
    fullPots = 0;
    beginEating = new Semaphore("beginEating", 0);
    mother * Mom = new mother(m, t);
    Mom->Begin();
    Running =(babyEagle * *) malloc(sizeof(babyEagle *) * n);
    for (int i = 1; i <= n; i ++) {
        Running[i] = new babyEagle(i, t);
        Running[i]->Begin();
    }
    Mom->Join();
    return(0);
}
