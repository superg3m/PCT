#include <iostream>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <cmath>
#include <string.h>
#include <time.h>
#include "thread.h"
int m;
int n;
int t;
int * potsVector;
MotherEagleThread * motherEagleThread;
BabyEagleThread * babyEagleThread;
int main(int argc, char * argv[]) {
    m = atoi(argv[1]);
    n = atoi(argv[2]);
    t = atoi(argv[3]);
    potsVector = new int[m];
    for (int i = 0; i < m; i ++) {
        potsVector[i] = 0;
    }
    char outputBuffer[1000];
    sprintf(outputBuffer, "MAIN: There are %d baby eagles, %d feading pots, and %d feedings.\nMAIN: Game starts!!!!!\n......\n", n, m, t);
    write(1, outputBuffer, strlen(outputBuffer));
    memset(outputBuffer, 0, sizeof(outputBuffer));
    motherEagleThread = new MotherEagleThread(t, potsVector, m, n);
    sprintf(outputBuffer, "Mother Eagle Started\n");
    write(1, outputBuffer, strlen(outputBuffer));
    memset(outputBuffer, 0, sizeof(outputBuffer));
    motherEagleThread->Begin();
    for (int k = 1; k <= n; k ++) {
        babyEagleThread = new BabyEagleThread(k, potsVector, m, t);
        sprintf(outputBuffer, "\tBaby Eagle %d started\n\n", k);
        write(1, outputBuffer, strlen(outputBuffer));
        memset(outputBuffer, 0, sizeof(outputBuffer));
        babyEagleThread->Begin();
    }
    motherEagleThread->Join();
    return 1;
}
