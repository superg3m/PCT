#include <iostream>
#include "thread.h"
using namespace std;
int fullPots = 0;
Semaphore * pots;
Mutex * wannaCallMother;
Mutex * waitForMother;
Semaphore * wakeMother;
Semaphore * retirementLock;
int wakingBaby = 0;
int main(int argc, char * argv[]) {
    int n;
    int m;
    int t;
    if (argc < 4) {
        cout << "Invalid number of commandline args";
        cout << "Expected: 3" << endl << "Received: ";
        cout << argc - 1 << endl;
        exit(- 1);
    }
    m = atoi(argv[1]);
    n = atoi(argv[2]);
    t = atoi(argv[3]);
    pots = new Semaphore("Pots Sem", 0);
    wannaCallMother = new Mutex("Wanna Call Mother");
    wakeMother = new Semaphore("Wake Mother", 0);
    retirementLock = new Semaphore("Ret Lock", 0);
    waitForMother = new Mutex("Sleep Lock");
    waitForMother->Lock();
    cout << "MAIN: There are ";
    cout << n << " baby eagles, ";
    cout << m << " feeding pots, and ";
    cout << t << " feedings " << endl;
    cout << "MAIN: Game starts!!!" << endl;
    BabyThread * * babyThreads =(BabyThread * *) malloc(sizeof(BabyThread *) * n);
    MotherThread * motherThread;
    motherThread = new MotherThread(m, t);
    motherThread->Begin();
    for (int i = 1; i <= n; i ++) {
        babyThreads[i - 1] = new BabyThread(i);
        babyThreads[i - 1]->Begin();
    }
    motherThread->Join();
    cout << "Mother eagle retires after serving ";
    cout << t << " feedings. ";
    cout << "Game is over!!!" << endl;
    free(babyThreads);
}
