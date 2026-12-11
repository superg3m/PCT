#include "thread.h"
#include <iostream>
#include <cstdlib>
int main(int argc, char * argv[]) {
    if (argc != 4) {
        std::cout << "Usage: " << argv[0] << " <pots> <eagles> <feedings>\n";
        return 1;
    }
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int t = atoi(argv[3]);
    if (m <= 0) m = 10;
    if (n <= 0) n = 10;
    if (t <= 0) t = 10;
    Mutex printMutex("printMutex");
    Mutex mutex("mutex");
    Semaphore potsSem("potsSem", m);
    Semaphore motherSem("motherSem", 0);
    Semaphore eatingCountSem("eatingCountSem", m);
    Semaphore babyEaglesDoneSem("babyEaglesDoneSem", 0);
    Semaphore allPotsFilledSem("allPotsFilledSem", 0);
    int * pots = new int[m]();
    int feedCount = t;
    int lastWakerId = - 1;
    printMutex.Lock();
    std::cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings.\n";
    printMutex.Unlock();
    MotherEagle mother(m, pots, mutex, potsSem, motherSem, feedCount, printMutex, babyEaglesDoneSem, allPotsFilledSem, lastWakerId, n);
    mother.Begin();
    BabyEagle * * eagles = new BabyEagle *[n];
    for (int i = 0; i < n; i ++) {
        eagles[i] = new BabyEagle(i + 1, pots, m, potsSem, motherSem, mutex, feedCount, printMutex, eatingCountSem, babyEaglesDoneSem, allPotsFilledSem, lastWakerId);
        eagles[i]->Begin();
    }
    for (int i = 0; i < n; i ++) {
        eagles[i]->Join();
        delete eagles[i];
    }
    delete[] eagles;
    mother.Join();
    delete[] pots;
    return 0;
}
