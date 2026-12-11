#include "thread.h"
#include <iostream>
using namespace std;
BabyEagle::BabyEagle(int id, int * pots, int numPots, Semaphore & potsSem, Semaphore & motherSem, Mutex & mutex, int & feedCount, Mutex & printMutex, Semaphore & eatingCountSem, Semaphore & babyEaglesDoneSem, Semaphore & allPotsFilledSem, int & lastWakerId) : id(id), pots(pots), potsSem(potsSem), motherSem(motherSem), mutex(mutex), feedCount(feedCount), printMutex(printMutex), eatingCountSem(eatingCountSem), babyEaglesDoneSem(babyEaglesDoneSem), allPotsFilledSem(allPotsFilledSem), lastWakerId(lastWakerId), numPots(numPots) {
}

MotherEagle::MotherEagle(int numPots, int * pots, Mutex & mutex, Semaphore & potsSem, Semaphore & motherSem, int & feedCount, Mutex & printMutex, Semaphore & babyEaglesDoneSem, Semaphore & allPotsFilledSem, int & lastWakerId, int numEagles) : numPots(numPots), pots(pots), mutex(mutex), potsSem(potsSem), motherSem(motherSem), feedCount(feedCount), printMutex(printMutex), initialFeedCount(feedCount), babyEaglesDoneSem(babyEaglesDoneSem), allPotsFilledSem(allPotsFilledSem), lastWakerId(lastWakerId), numEagles(numEagles) {
}

void BabyEagle::ThreadFunc() {
    printMutex.Lock();
    cout << string(id, ' ') << "Baby eagle " << id << " started." << endl;
    printMutex.Unlock();
    while (1) {
        Delay();
        ready_to_eat();
        Delay();
        finish_eating();
    }
}

void BabyEagle::ready_to_eat() {
    mutex.Lock();
    bool shouldExit =(feedCount <= 0);
    mutex.Unlock();
    if (shouldExit) {
        babyEaglesDoneSem.Signal();
        allPotsFilledSem.Signal();
        potsSem.Signal();
        Exit();
        return;
    }
    printMutex.Lock();
    cout << string(id, ' ') << "Baby eagle " << id << " is ready to eat." << endl;
    printMutex.Unlock();
    mutex.Lock();
    bool allEmpty = true;
    for (int i = 0; i < numPots; i ++) {
        if (pots[i] != 0) {
            allEmpty = false;
            break;
        }
    }
    if (allEmpty) {
        lastWakerId = id;
        printMutex.Lock();
        cout << string(id, ' ') << "Baby eagle " << id << " sees all feeding pots are empty and wakes up the mother." << endl;
        printMutex.Unlock();
        mutex.Unlock();
        motherSem.Signal();
    } else {
        mutex.Unlock();
    }
    allPotsFilledSem.Wait();
    potsSem.Wait();
    eatingCountSem.Wait();
    mutex.Lock();
    int pot = - 1;
    for (int i = 0; i < numPots; i ++) {
        if (pots[i] == 1) {
            pot = i;
            pots[i] = 2;
            printMutex.Lock();
            cout << string(id, ' ') << "Baby eagle " << id << " is eating using feeding pot " << pot << "." << endl;
            printMutex.Unlock();
            break;
        }
    }
    mutex.Unlock();
}

void BabyEagle::finish_eating() {
    mutex.Lock();
    for (int i = 0; i < numPots; i ++) {
        if (pots[i] == 2) {
            pots[i] = 0;
            break;
        }
    }
    mutex.Unlock();
    printMutex.Lock();
    cout << string(id, ' ') << "Baby eagle " << id << " finishes eating." << endl;
    printMutex.Unlock();
    eatingCountSem.Signal();
    potsSem.Signal();
}

void MotherEagle::ThreadFunc() {
    printMutex.Lock();
    cout << "Mother eagle started." << endl;
    printMutex.Unlock();
    while (feedCount > 0) {
        goto_sleep();
        Delay();
        food_ready();
        Delay();
    }
}

void MotherEagle::goto_sleep() {
    printMutex.Lock();
    cout << "Mother eagle takes a nap." << endl;
    printMutex.Unlock();
    motherSem.Wait();
    mutex.Lock();
    int currentWaker = lastWakerId;
    mutex.Unlock();
    printMutex.Lock();
    cout << "Mother eagle is awoke by baby eagle " << currentWaker << " and starts preparing food." << endl;
    printMutex.Unlock();
}

void MotherEagle::food_ready() {
    mutex.Lock();
    for (int i = 0; i < numPots; i ++) {
        pots[i] = 1;
    }
    bool isLastFeeding =(feedCount == 1);
    feedCount --;
    mutex.Unlock();
    printMutex.Lock();
    cout << "Mother eagle says \"Feeding (" <<(initialFeedCount - feedCount) << ")\"" << endl;
    printMutex.Unlock();
    for (int i = 0; i < numPots; i ++) {
        allPotsFilledSem.Signal();
        potsSem.Signal();
    }
    if (isLastFeeding) {
        for (int i = 0; i < numEagles; i ++) {
            allPotsFilledSem.Signal();
            potsSem.Signal();
        }
        for (int i = 0; i < numEagles; i ++) {
            babyEaglesDoneSem.Wait();
        }
        printMutex.Lock();
        cout << "Mother eagle retires after serving " << initialFeedCount << " feedings. Game is over!!!" << endl;
        printMutex.Unlock();
        Exit();
    }
}
