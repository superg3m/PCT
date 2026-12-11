#include <iostream>
#include "thread.h"
using namespace std;
Semaphore * mutex = nullptr;
Semaphore * wakeupSem = nullptr;
Semaphore * foodReadySem = nullptr;
Semaphore * printMutex = nullptr;
Semaphore * startupSync = nullptr;
bool * feedingPots = nullptr;
int numPots = 0;
int numEagles = 0;
int feedingCount = 0;
int activeEaters = 0;
int wakingEagle = 0;
bool motherActive = true;
string getIndent(int id) {
    string indent;
    for (int i = 0; i < id; i ++) {
        indent += " ";
    }
    return indent;
}

BabyEagle::BabyEagle(int id) : eagleId(id), potId(- 1) {
}

void BabyEagle::ready_to_eat() {
    mutex->Wait();
    if (! motherActive && activeEaters == 0) {
        mutex->Signal();
        return;
    }
    printMutex->Wait();
    cout << getIndent(eagleId) << "Baby eagle " << eagleId << " is ready to eat!" << endl;
    printMutex->Signal();
    bool found = false;
    for (int i = 0; i < numPots && ! found; i ++) {
        if (feedingPots[i]) {
            feedingPots[i] = false;
            potId = i + 1;
            activeEaters ++;
            found = true;
            printMutex->Wait();
            cout << getIndent(eagleId) << "Baby eagle " << eagleId << " is eating using feeding pot " << potId << "." << endl;
            printMutex->Signal();
        }
    }
    if (! found && motherActive) {
        if (activeEaters == 0 && wakingEagle == 0) {
            wakingEagle = eagleId;
            printMutex->Wait();
            cout << getIndent(eagleId) << "Baby eagle " << eagleId << " sees all feeding pots are empty and wakes up the mother." << endl;
            printMutex->Signal();
            mutex->Signal();
            wakeupSem->Signal();
            foodReadySem->Wait();
            return;
        }
        mutex->Signal();
        foodReadySem->Wait();
        return;
    }
    mutex->Signal();
}

void BabyEagle::finish_eating() {
    if (potId != - 1) {
        mutex->Wait();
        activeEaters --;
        printMutex->Wait();
        cout << getIndent(eagleId) << "Baby eagle " << eagleId << " finishes eating." << endl;
        printMutex->Signal();
        potId = - 1;
        mutex->Signal();
        Delay();
    }
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    startupSync->Wait();
    printMutex->Wait();
    cout << getIndent(eagleId) << "Baby eagle " << eagleId << " started." << endl;
    printMutex->Signal();
    startupSync->Signal();
    Delay();
    while (true) {
        mutex->Wait();
        if (! motherActive && activeEaters == 0) {
            mutex->Signal();
            break;
        }
        mutex->Signal();
        ready_to_eat();
        if (potId != - 1) {
            Delay();
            finish_eating();
        }
        Delay();
    }
    Exit();
}

MotherEagle::MotherEagle(int m, int t) : totalPots(m), maxFeedings(t) {
}

void MotherEagle::goto_sleep() {
    printMutex->Wait();
    cout << "Mother eagle takes a nap." << endl;
    printMutex->Signal();
    wakeupSem->Wait();
}

void MotherEagle::food_ready() {
    printMutex->Wait();
    cout << "Mother eagle is awoke by baby eagle " << wakingEagle << " and starts preparing food." << endl;
    printMutex->Signal();
    Delay();
    mutex->Wait();
    feedingCount ++;
    printMutex->Wait();
    cout << "Mother eagle says \"Feeding (" << feedingCount << ")\"" << endl;
    printMutex->Signal();
    for (int i = 0; i < totalPots; i ++) {
        feedingPots[i] = true;
    }
    wakingEagle = 0;
    if (feedingCount == maxFeedings) {
        mutex->Signal();
        for (int i = 0; i < numEagles; i ++) {
            foodReadySem->Signal();
        } while (true) {
            Delay();
            mutex->Wait();
            bool allDone = true;
            for (int i = 0; i < numPots; i ++) {
                if (feedingPots[i]) {
                    allDone = false;
                    break;
                }
            }
            if (activeEaters > 0) {
                allDone = false;
            }
            if (allDone) {
                motherActive = false;
                printMutex->Wait();
                cout << "Mother eagle retires after serving " << maxFeedings << " feedings. Game is over!!!" << endl;
                printMutex->Signal();
                for (int i = 0; i < numEagles; i ++) {
                    foodReadySem->Signal();
                }
                mutex->Signal();
                Thread::Exit();
                return;
            }
            mutex->Signal();
        }
    } else {
        mutex->Signal();
        for (int i = 0; i < numEagles; i ++) {
            foodReadySem->Signal();
        }
        printMutex->Wait();
        cout << "Mother eagle takes a nap." << endl;
        printMutex->Signal();
    }
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    Delay();
    printMutex->Wait();
    cout << "Mother eagle started." << endl;
    printMutex->Signal();
    while (feedingCount < maxFeedings) {
        goto_sleep();
        food_ready();
    } while (true) {
        mutex->Wait();
        if (activeEaters == 0) {
            mutex->Signal();
            break;
        }
        mutex->Signal();
        Delay();
    }
    printMutex->Wait();
    cout << "Mother eagle retires after serving " << maxFeedings << " feedings. Game is over!!!" << endl;
    printMutex->Signal();
    Exit();
}
