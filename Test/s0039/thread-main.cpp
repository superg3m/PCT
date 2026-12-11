#include "thread.h"
#include <ThreadClass.h>
#include <iostream>
#include <cmath>
using namespace std;
int main(int argc, char * * argv) {
    if (argc<4) {
        cout << "Invalid amount of starting arguments\n";
        return 1;
    }
    int bowls = atoi(argv[1]);
    int birds = atoi(argv[2]);
    int rounds = atoi(argv[3]);
    cout << "MAIN: There are " <<(birds) << " baby eagles, " <<(bowls) << " feeding pots, and " <<(rounds) << " feedings.\nMAIN: Game starts!!!!!\n";
    Mutex * oBowlsLock = new Mutex("openBowlsLock");
    Mutex * fBowlsLock = new Mutex("filledBowlsLock");
    Mutex * printLock = new Mutex("checkLock");
    Semaphore * wakeSignal = new Semaphore("wakeMother", 0);
    int openBowls = bowls;
    int filledBowls = 0;
    int currentRound = 0;
    eagle * run[birds + 1];
    for (int i = 0; i<birds + 1; i ++) {
        run[i] = new eagle(i, bowls, rounds, & openBowls, & filledBowls, oBowlsLock, fBowlsLock, wakeSignal, printLock, & currentRound);
        run[i]->Begin();
    }
    for (int i = 0; i<birds + 1; i ++) {
        run[i]->Join();
        delete(run[i]);
    }
    cout << "Mother eagle retires after serving " << rounds << " feedings. Game is over!!!\n";
    return 0;
}
