#include <iostream>
#include "thread.h"
using namespace std;
int main(int argc, char * argv[]) {
    int m = 10, n = 10, t = 10;
    if (argc == 4) {
        m = atoi(argv[1]);
        n = atoi(argv[2]);
        t = atoi(argv[3]);
        if (m == 0) m = 10;
        if (n == 0) n = 10;
        if (t == 0) t = 10;
    }
    if (m > n || n > 20 || m <= 0 || t <= 0) {
        cout << "Invalid parameters. Must satisfy: 0 < m <= n <= 20 and t > 0" << endl;
        Exit();
        return 1;
    }
    numPots = m;
    numEagles = n;
    cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << endl;
    cout << "MAIN: Game starts!!!!!" << endl;
    mutex = new Semaphore("Mutex", 1);
    wakeupSem = new Semaphore("Wakeup", 0);
    foodReadySem = new Semaphore("FoodSem", 0);
    printMutex = new Semaphore("PrintMutex", 1);
    startupSync = new Semaphore("StartupSync", 1);
    feedingPots = new bool[m]();
    BabyEagle * * babies = new BabyEagle *[n];
    MotherEagle * mother = new MotherEagle(m, t);
    for (int i = 0; i < n; i ++) {
        babies[i] = new BabyEagle(i + 1);
        babies[i]->Begin();
    }
    mother->Begin();
    mother->Join();
    for (int i = 0; i < n; i ++) {
        babies[i]->Join();
        delete babies[i];
    }
    delete[] babies;
    delete mother;
    delete[] feedingPots;
    delete mutex;
    delete wakeupSem;
    delete foodReadySem;
    delete printMutex;
    delete startupSync;
    Exit();
    return 0;
}
