#include <stdio.h>
#include <stdlib.h>
#include <ThreadClass.h>
#include <iostream>
#include <string.h>
#include "thread.h"
using namespace std;
int main(int argc, char * * argv) {
    char buffer[100];
    if (argc < 4) {
        sprintf(buffer, "Usage: prog4 <m> <n> <t>\n");
        write(1, buffer, strlen(buffer));
        return 0;
    }
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int t = atoi(argv[3]);
    sprintf(buffer, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", n, m, t);
    write(1, buffer, strlen(buffer));
    Mutex * feedingPots[m];
    for (int i = 0; i < m; i ++) {
        feedingPots[i] = new Mutex("Feeding Pots", 0);
    }
    Mutex * sleepMutex = new Mutex("Sleep Mutex", 0);
    int potsRemaining = m;
    sprintf(buffer, "MAIN: Game starts!!!!!\n");
    write(1, buffer, strlen(buffer));
    MotherEagle * motherThread = new MotherEagle(t, feedingPots, sleepMutex, potsRemaining);
    motherThread->Begin();
    BabyEagle * babyThreads[n];
    for (int i = 0; i < n; i ++) {
        babyThreads[i] = new BabyEagle(i + 1, feedingPots, sleepMutex, potsRemaining);
        babyThreads[i]->Begin();
    }
}
