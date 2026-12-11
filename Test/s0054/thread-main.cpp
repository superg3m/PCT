#include <ThreadClass.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <cmath>
#include <sys/shm.h>
#include "thread.h"
#define MOTHER 0
int * * B;
int pots = 0;
int eagles = 0;
int feedings = 0;
int main(int argc, char * argv[]) {
    if (argc>3) {
        pots = atoi(argv[1]);
        eagles = atoi(argv[2]);
        feedings = atoi(argv[3]);
    }
    if (pots == 0) {
        pots = 10;
    }
    if (eagles == 0) {
        eagles = 10;
    }
    if (feedings == 0) {
        feedings = 10;
    }
    char outputBuf[100];
    cout << "MAIN: There are " << eagles << " baby eagles, ";
    cout << pots << " feeding pots, and " << feedings;
    cout << " feedings." << endl << "MAIN: Game starts!!!!!";
    cout << endl << endl;
    thread * running[eagles + 1];
    running[0] = new thread(MOTHER, feedings, pots, eagles);
    running[0]->Begin();
    for (int i = 1; i <= eagles; i ++) {
        running[i] = new thread(i, feedings, pots, eagles);
        running[i]->Begin();
    }
    running[0]->Join();
    Exit();
}
