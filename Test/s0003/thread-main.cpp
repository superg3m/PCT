#include "thread.h"
Semaphore * mutex, * sleeping, * waiting, * potQueue, * * pots;
int food, numWaiting, notified;
bool output, * available;
int main(int argc, char * argv[]) {
    mutex = new Semaphore("x", 1);
    sleeping = new Semaphore("s", 0);
    waiting = new Semaphore("w", 0);
    numWaiting = 0;
    food = 0;
    notified = - 1;
    output = true;
    char buffer[BUF_SIZE];
    int numPots = atoi(argv[1]) > 0 ? atoi(argv[1]) : 10;
    int numBabies = atoi(argv[2]) > 0 ? atoi(argv[2]) : 10;
    int numFeedings = atoi(argv[3]) > 0 ? atoi(argv[3]) : 10;
    potQueue = new Semaphore("q", numPots);
    pots =(Semaphore * *) malloc(sizeof(Semaphore) * numPots);
    for (int i = 0; i < numPots; i ++) pots[i] = new Semaphore("", 0);
    available =(bool *) malloc(sizeof(bool) * numPots);
    sprintf(buffer, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\nMAIN: Game starts!!!!!\n", numBabies, numPots, numFeedings);
    cout << buffer;
    MotherThread * mother = new MotherThread(numBabies, numFeedings, numPots);
    mother->Begin();
    mother->Join();
    return 0;
}
