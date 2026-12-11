#include <ThreadClass.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <math.h>
#include "./thread.h"
#define DELAY
int main(int argc, char * argv[]) {
    char msg[256];
    int p;
    p = atoi(argv[1]);
    int b;
    b = atoi(argv[2]);
    eagle * eagles[b];
    int f;
    f = atoi(argv[3]);
    fpots =(int *) malloc(p * sizeof(int));
    for (int i = 0; i<p; i ++) {
        fpots[i] = 0;
    }
    int completedfeeding = 0;
    sprintf(msg, "Main: There are %d baby eagles, %d feeding pots, and %d feedings\n", b, p, f);
    write(1, msg, strlen(msg));
    sprintf(msg, "Main: Game Starts!!!\n");
    write(1, msg, strlen(msg));
    hasFood = new Semaphore("needFood", 0);
    check = new Mutex();
    motherEagle * m = new motherEagle(f, p);
    m->Begin();
    for (int i = 0; i<b; i ++) {
        eagles[i] = new eagle(i + 1, p);
        eagles[i]->Begin();
    }
    m->Join();
    for (int i = 0; i<b; i ++) {
        eagles[i]->Join();
    }
    sprintf(msg, "  Mother Eagle retires after %d feedings | Game is Over!!!\n", f);
    write(1, msg, strlen(msg));
    free(fpots);
    return(1);
}
