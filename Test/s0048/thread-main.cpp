#include <iostream>
#include <unistd.h>
#include <sys/ipc.h>
#include <ThreadClass.h>
#include "thread.h"
using namespace std;
int podCounter;
int main(int argc, char * argv[]) {
    char buf[512];
    int l = 0;
    int pods = stol(argv[1]);
    int eagles = stol(argv[2]);
    int cycles = stol(argv[3]);
    podCounter = 0;
    l = snprintf(buf, sizeof(buf), "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", eagles, pods, cycles);
    write(1, buf, l);
    l = snprintf(buf, sizeof(buf), "MAIN: Game starts!!!!!\n");
    write(1, buf, l);
    MotherEagle * mThread = new MotherEagle(pods, eagles, cycles);
    BabyEagle * bThreads[eagles];
    mThread->Begin();
    l = snprintf(buf, sizeof(buf), "Mother Eagle started\n");
    write(1, buf, l);
    for (int i = 0; i< eagles; i ++) {
        bThreads[i] = new BabyEagle(i + 1);
        bThreads[i]->Begin();
        l = snprintf(buf, sizeof(buf), "%*cBaby Eagle %d started\n", i + 1, ' ', i + 1);
        write(1, buf, l);
    }
    mThread->Join();
    return 0;
}
