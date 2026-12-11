#include <ThreadClass.h>
#include "thread.h"
#include <iostream>
#include <cstring>
using namespace std;
int main(int argc, char * argv[]) {
    int numPots = atoi(argv[1]);
    int numBabies = atoi(argv[2]);
    int numFeedings = atoi(argv[3]);
    if (numPots == 0) numPots = 10;
    if (numBabies == 0) numBabies = 10;
    if (numFeedings == 0) numFeedings = 10;
    char buffer[300];
    sprintf(buffer, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings. \n", numBabies, numPots, numFeedings);
    write(1, buffer, strlen(buffer));
    sprintf(buffer, "MAIN: Game starts!!!\n");
    write(1, buffer, strlen(buffer));
    int numFilled = 0;
    int babiesExited = 0;
    bool doneFeeding = false;
    Semaphore * potLimit = new Semaphore("", numPots);
    Mutex * eat = new Mutex("", 0);
    Semaphore * wakeMom = new Semaphore("", 0);
    Semaphore * potsEmpty = new Semaphore("", numPots);
    Semaphore * momDone = new Semaphore("", 0);
    BabyEagleThread * babyThreads[numBabies];
    MotherEagleThread * mother = new MotherEagleThread(wakeMom, potsEmpty, numFeedings, numPots, 0, & numFilled, & doneFeeding, numBabies, & babiesExited, potLimit, momDone);
    mother->Begin();
    sprintf(buffer, "Mother eagle started. \n");
    write(1, buffer, strlen(buffer));
    int len = 0;
    for (int i = 1; i <= numBabies; i ++) {
        babyThreads[i - 1] = new BabyEagleThread(potLimit, eat, wakeMom, potsEmpty, & numFilled, i, & doneFeeding, & babiesExited, momDone);
        babyThreads[i - 1]->Begin();
        len = 0;
        for (int j = 0; j<i; j ++) len += sprintf(buffer + len, " ");
        sprintf(buffer + len, "Baby eagle %d started. \n", i);
        write(1, buffer, strlen(buffer));
    }
    mother->Join();
    for (int i = 0; i<numBabies; i ++) babyThreads[i]->Join();
    return 0;
}
