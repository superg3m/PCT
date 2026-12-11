#include "thread.h"
#include <iostream>
#include <cstdlib>
#include <algorithm>
int main(int argc, char * argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <m> <n> <t>" << std::endl;
        return 1;
    }
    int m = std::max(1, std::atoi(argv[1]));
    int n = std::max(1, std::atoi(argv[2]));
    int t = std::max(1, std::atoi(argv[3]));
    std::cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << std::endl;
    std::cout << "MAIN: Game starts!!!!!" << std::endl;
    Semaphore * potsEmpty = new Semaphore("PotsEmpty", 0);
    Semaphore * wakeupMother = new Semaphore("WakeupMother", 0);
    Semaphore * potsAvailable = new Semaphore("PotsAvailable", m);
    Mutex * lock = new Mutex("Lock");
    Mutex * outputLock = new Mutex("OutputLock");
    int * portions = new int(0);
    bool * motherIsSleeping = new bool(true);
    bool * gameOver = new bool(false);
    int * waitingBabies = new int(0);
    int * waitingBabiesCount = new int(0);
    bool * potsInUse = new bool[m];
    for (int i = 0; i < m; ++ i) {
        potsInUse[i] = false;
    }
    MotherEagle mother(m, t, n, potsEmpty, wakeupMother, lock, portions, motherIsSleeping, gameOver, waitingBabies, waitingBabiesCount, outputLock);
    mother.Begin();
    BabyEagle * eagles[100];
    for (int i = 0; i < n; ++ i) {
        eagles[i] = new BabyEagle(i + 1, m, potsEmpty, wakeupMother, potsAvailable, lock, portions, motherIsSleeping, gameOver, waitingBabies, waitingBabiesCount, potsInUse, outputLock);
        eagles[i]->Begin();
    }
    mother.Join();
    for (int i = 0; i < n; ++ i) {
        eagles[i]->Join();
    }
    delete potsEmpty;
    delete wakeupMother;
    delete potsAvailable;
    delete lock;
    delete outputLock;
    delete portions;
    delete motherIsSleeping;
    delete gameOver;
    delete waitingBabies;
    delete waitingBabiesCount;
    delete[] potsInUse;
    for (int i = 0; i < n; ++ i) {
        delete eagles[i];
    }
    return 0;
}
