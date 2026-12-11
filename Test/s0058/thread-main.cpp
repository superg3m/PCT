#include <iostream>
#include <stdio.h>
#include <cstring>
#include <math.h>
#include "thread.h"
#include <vector>
int main(int argc, char * argv[]) {
    int potCount = stoi(argv[1]);
    int babyCount = stoi(argv[2]);
    int feedings = stoi(argv[3]);
    char buf[100];
    sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", babyCount, potCount, feedings);
    write(1, buf, strlen(buf));
    sprintf(buf, "MAIN: Let the game begin!!!!!!!!!!!!!!\n");
    write(1, buf, strlen(buf));
    thread * threads[babyCount + 1];
    for (int j = 0; j <= babyCount; j ++) {
        threads[j] = new thread(j, potCount, feedings);
        threads[j]->Begin();
    }
    for (int j = 0; j <= babyCount; j ++) {
        threads[j]->Join();
    }
    Exit();
    return 0;
}
