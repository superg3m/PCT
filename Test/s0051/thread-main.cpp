#include <ThreadClass.h>
#include "thread.h"
#include <iostream>
#include <iomanip>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
using namespace std;
int main(int argc, char * * argv) {
    stringstream buf;
    if (argc < 3) {
        buf << "MAIN: Please provide three command line arguments" << endl;
        cerr << buf.str();
        buf.str("");
        exit(1);
    }
    int m = stoi(argv[1]);
    int n = stoi(argv[2]);
    int t = stoi(argv[3]);
    if (m == 0) m = 10;
    if (n == 0) n = 10;
    if (t == 0) t = 10;
    if (m > n) {
        buf << "MAIN: There cannot be more feeding pots than baby eagles!" << endl;
        cerr << buf.str();
        buf.str("");
        exit(1);
    }
    buf << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << endl << "MAIN: Game starts!" << endl;
    cout << buf.str();
    buf.str("");
    bool * potFull =(bool *) malloc(m * sizeof(bool));
    bool * potBeingEatenFrom =(bool *) malloc(m * sizeof(bool));
    bool noMoreFeedings = false;
    int signalingBabyEagle = - 1;
    for (int i = 0; i < m; i ++) {
        potFull[i] = false;
        potBeingEatenFrom[i] = false;
    }
    Mutex * checkPotsMutex = new Mutex("checkPots");
    Semaphore * wakeUpSemaphore = new Semaphore("wakeUp", 0);
    Semaphore * potsRefilledSemaphore = new Semaphore("potsRefilled", 0);
    Semaphore * babyFinishedSemaphore = new Semaphore("babyFinished", 0);
    MotherThread * motherThread = new MotherThread(t, m, n, & signalingBabyEagle, potFull, & noMoreFeedings, wakeUpSemaphore, potsRefilledSemaphore, babyFinishedSemaphore);
    motherThread->Begin();
    BabyThread * babyThreads[n];
    for (int i = 1; i <= n; i ++) {
        babyThreads[i] = new BabyThread(i, m, & signalingBabyEagle, & noMoreFeedings, potFull, potBeingEatenFrom, wakeUpSemaphore, potsRefilledSemaphore, babyFinishedSemaphore, checkPotsMutex);
        babyThreads[i]->Begin();
    }
    for (int i = 1; i <= n; i ++) babyThreads[i]->Join();
    motherThread->Join();
    free(potFull);
    free(potBeingEatenFrom);
    exit(0);
}
