#include "thread.h"
MotherThread::MotherThread(int numBabies, int feedings, int pots) : numFeedings(feedings), numPots(pots) {
    for (int i = 1; i <= numBabies; i ++) {
        BabyThread * t = new BabyThread(i, pots);
        t->Begin();
    }
    cout << "Mother eagle started.\n";
}

void MotherThread::ThreadFunc() {
    Thread::ThreadFunc();
    extern Semaphore * sleeping, * waiting, * mutex;
    extern bool output;
    extern int notified;
    char buffer[BUF_SIZE];
    for (int i = 1; i <= numFeedings; i ++) {
        goToSleep();
        sprintf(buffer, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", notified);
        cout << buffer;
        Delay();
        foodReady(i);
        Delay();
    }
    output = false;
    sleeping->Wait();
    mutex->Wait();
    sprintf(buffer, "Mother eagle retires after serving %d feedings. Game is over!!!\n", numFeedings);
    cout << buffer;
    Exit();
}

void MotherThread::goToSleep() {
    extern Semaphore * sleeping, * waiting;
    cout << "Mother eagle takes a nap\n";
    sleeping->Wait();
}

void MotherThread::foodReady(int feedingNum) {
    extern Semaphore * mutex, * * pots, * waiting;
    extern int food, numWaiting, notified;
    char buffer[BUF_SIZE];
    mutex->Wait();
    food = numPots;
    for (int i = 0; i < numPots; i ++) {
        pots[i]->Signal();
    }
    notified = - 1;
    while (numWaiting > 0) {
        waiting->Signal();
        numWaiting --;
    }
    sprintf(buffer, "Mother eagle says \"Feeding (%d)\"\n", feedingNum);
    cout << buffer;
    mutex->Signal();
}

BabyThread::BabyThread(int n, int pots) : num(n), numPots(pots), pot(- 1) {
    char buffer[BUF_SIZE];
    for (int i = 0; i < n; i ++) sprintf(buffer + strlen(buffer), "  ");
    sprintf(buffer + strlen(buffer), "Baby eagle %d started.\n", n);
    cout << buffer;
}

void BabyThread::ThreadFunc() {
    Thread::ThreadFunc();
    while (1) {
        Delay();
        readyToEat();
        Delay();
        finishEating();
    }
}

void BabyThread::readyToEat() {
    extern Semaphore * waiting, * potQueue, * mutex, * sleeping, * queue, * * pots;
    extern int food, numWaiting, notified;
    extern bool * available, output;
    char buffer[BUF_SIZE];
    for (int i = 0; i < num; i ++) sprintf(buffer + strlen(buffer), "  ");
    sprintf(buffer + strlen(buffer), "Baby eagle %d is ready to eat!\n", num);
    cout << buffer;
    potQueue->Wait();
    if (0 == food) {
        mutex->Wait();
        if (- 1 == notified) {
            if (output) {
                buffer[0] = '\0';
                for (int i = 0; i < num; i ++) sprintf(buffer + strlen(buffer), "  ");
                sprintf(buffer + strlen(buffer), "Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", num);
                cout << buffer;
            }
            sleeping->Signal();
            notified = num;
        }
        mutex->Signal();
        numWaiting ++;
        waiting->Wait();
    }
    for (int i = 0; i < numPots; i ++) {
        mutex->Wait();
        if (available[i]) {
            available[i] = false;
            pot = i;
        }
        mutex->Signal();
        if (- 1 != pot) {
            pots[pot]->Wait();
            mutex->Wait();
            buffer[0] = '\0';
            for (int i = 0; i < num; i ++) sprintf(buffer + strlen(buffer), "  ");
            sprintf(buffer + strlen(buffer), "Baby eagle %d is eating using feeding pot %d.\n", num, pot);
            cout << buffer;
            mutex->Signal();
        }
    }
}

void BabyThread::finishEating() {
    extern Semaphore * * pots, * mutex, * potQueue;
    extern int food;
    extern bool * available;
    char buffer[BUF_SIZE];
    mutex->Wait();
    food --;
    available[pot] = true;
    pot = - 1;
    potQueue->Signal();
    buffer[0] = '\0';
    for (int i = 0; i < num; i ++) sprintf(buffer + strlen(buffer), "  ");
    sprintf(buffer + strlen(buffer), "Baby eagle %d finishes eating.\n", num);
    cout << buffer;
    mutex->Signal();
}
