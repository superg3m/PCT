#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <iostream>
#include <iomanip>
#include "thread.h"
using namespace std;
Semaphore * wakeMotherEagle;
Semaphore * motherEagleSleeping;
Semaphore * hungryBabyEagle;
Semaphore * eagleEating;
Semaphore * eaglesMutex;
int feedingPotCount;
int fullFeedingPotCount;
int main(int argc, char * argv[]) {
    char buffer[1024];
    if (argc != 4) {
        sprintf(buffer, "Error: Please input the correct number of inputs.\n");
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
        exit(1);
    }
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int t = atoi(argv[3]);
    if (m == 0) {
        m = 10;
    }
    if (n == 0) {
        n = 10;
    }
    if (t == 0) {
        t = 10;
    }
    if (t < 0) {
        sprintf(buffer, "Error: Please make t greater than 0.\n");
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
        exit(1);
    } else if ((m > n) ||(m > 20) ||(n > 20) ||(m < 0) ||(n < 0)) {
        sprintf(buffer, "Error: m and/ or m are not valid inputs.\n");
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
        exit(1);
    }
    feedingPotCount = m;
    fullFeedingPotCount = 0;
    wakeMotherEagle = new Semaphore("", 0);
    motherEagleSleeping = new Semaphore("", 0);
    hungryBabyEagle = new Semaphore("", 0);
    eagleEating = new Semaphore("", feedingPotCount);
    eaglesMutex = new Semaphore("", 1);
    sprintf(buffer, "Main: There are %d baby eagles, %d feeding pots, and %d feedings.\n", n, m, t);
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "Main: Game starts!!!!!\n");
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    babyEagles * EagleCount[n];
    motherEagle Mom(t);
    Mom.Begin();
    for (int i = 0; i < n; i ++) {
        EagleCount[i] = new babyEagles(i);
        EagleCount[i]->Begin();
    }
    for (int i = 0; i < n; i ++) {
        EagleCount[i]->Join();
    }
    Mom.Join();
    sprintf(buffer, "Mother eagle retires after serving %d feedings. Game ends!!!\n", t);
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    return 0;
}
