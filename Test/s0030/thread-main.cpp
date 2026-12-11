#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "./thread.h"
#define DELAY
int main(int argc, char * argv[]) {
    int p = atoi(argv[1]);
    int b = atoi(argv[2]);
    int f = atoi(argv[3]);
    babyEagle * beagle[b];
    char buf[200];
    timesFed = 0;
    awake = 0;
    needFood = new Semaphore("needFood", 0);
    reading = new Mutex();
    potArray =(int *) malloc(p * sizeof(int));
    for (int i = 0; i < p; i ++) {
        potArray[i] = 0;
    }
    sprintf(buf, "Main: There are %d baby eagles, %d feeding pots, and %d feedings\n", b, p, f);
    write(1, buf, strlen(buf));
    sprintf(buf, "Main: Game Starts!!!\n");
    write(1, buf, strlen(buf));
    mother * m = new mother(0, p, f);
    m->Begin();
    for (int i = 0; i < b; i ++) {
        beagle[i] = new babyEagle(i + 1, p);
        beagle[i]->Begin();
    }
    m->Join();
    for (int i = 0; i < b; i ++) {
        beagle[i]->Join();
    }
    sprintf(buf, "Mother Eagle retires after %d feedings | Game is Over!!!\n", timesFed);
    write(1, buf, strlen(buf));
    free(potArray);
    return(1);
}
