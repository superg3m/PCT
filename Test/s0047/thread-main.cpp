#include "thread.h"
#include <ThreadClass.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
using namespace std;
Semaphore * eaglesDone;
int * bowls;
int main(int argc, char * * argv) {
    char writeBuffer[128];
    memset(writeBuffer, 0, sizeof(writeBuffer));
    if (argc != 4) {
        write(1, "Usage: ./prog4 m n t\n", 22);
        return - 1;
    };
    int feedingPots = atoi(argv[1]);
    if (feedingPots == 0) feedingPots = 10;
    int eagles = atoi(argv[2]);
    if (eagles == 0) eagles = 10;
    eagleCount = eagles;
    int cycles = atoi(argv[3]);
    if (cycles == 0) cycles = 10;
    bowls = new int[feedingPots];
    for (int i = 0; i < feedingPots; i ++) {
        bowls[i] = 0;
    }
    bowlCount = feedingPots;
    feedingsToExecute = cycles;
    eaglesDone = new Semaphore("eaglesDone", bowlCount);
    sprintf(writeBuffer, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", eagles, feedingPots, cycles);
    write(1, writeBuffer, strlen(writeBuffer));
    sprintf(writeBuffer, "MAIN: Game starts!!!!!\n");
    write(1, writeBuffer, strlen(writeBuffer));
    eagle * * threadArray = new eagle *[eagles];
    mother * m = new mother();
    for (int i = 0; i < eagles; i ++) {
        threadArray[i] = new eagle(i + 1);
        threadArray[i]->Begin();
    }
    m->Begin();
    for (int i = 0; i < eagles; i ++) {
        threadArray[i]->Join();
    }
    m->Join();
    for (int i = 0; i < eagles; i ++) {
        delete threadArray[i];
    };
    delete m;
    delete threadArray;
    delete eaglesDone;
    Exit();
};
