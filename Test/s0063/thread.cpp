#include "thread.h"
#include <iostream>
using namespace std;
Semaphore feedingPots("FeedingPots", 0);
Semaphore motherWakeup("MotherWakeup", 0);
Semaphore motherReady("MotherReady", 0);
Semaphore eatPermission("EatPermission", 0);
Mutex potLock("PotLock");
Mutex outputLock("OutputLock");
int availablePots = 0;
bool wakeSignalSent = false;
Mutex wakeSignalLock("WakeSignalLock");
MotherEagle::MotherEagle(int numFeedings, int pots) : totalFeedings(numFeedings), potCount(pots), feedingsCompleted(0) {
}

BabyEagle::BabyEagle(int id) : eagleID(id) {
}

bool allFeedingsComplete = false;
void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    outputLock.Lock();
    cout << "Mother eagle started." << endl;
    outputLock.Unlock();
    while (feedingsCompleted < totalFeedings) {
        outputLock.Lock();
        cout << "Mother eagle takes a nap." << endl;
        outputLock.Unlock();
        motherWakeup.Wait();
        outputLock.Lock();
        cout << "Mother eagle is awoken by a baby eagle and starts preparing food." << endl;
        outputLock.Unlock();
        Delay();
        potLock.Lock();
        availablePots = potCount;
        potLock.Unlock();
        for (int i = 0; i < potCount; i ++) {
            feedingPots.Signal();
        }
        feedingsCompleted ++;
        outputLock.Lock();
        cout << "Mother eagle says \"Feeding (" << feedingsCompleted << ")\"" << endl;
        outputLock.Unlock();
        wakeSignalLock.Lock();
        wakeSignalSent = false;
        wakeSignalLock.Unlock();
    }
    allFeedingsComplete = true;
    for (int i = 0; i < potCount; i ++) {
        feedingPots.Signal();
    }
    outputLock.Lock();
    cout << "Mother eagle retires after serving " << totalFeedings << " feedings. Game is over!!!" << endl;
    outputLock.Unlock();
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    int maxIndent = 10;
    string indent((eagleID * 2) % maxIndent, ' ');
    outputLock.Lock();
    cout << indent << "Baby eagle " << eagleID << " started." << endl;
    outputLock.Unlock();
    while (true) {
        Delay();
        potLock.Lock();
        if (availablePots <= 0) {
            if (allFeedingsComplete) {
                potLock.Unlock();
                break;
            }
            wakeSignalLock.Lock();
            if (! wakeSignalSent) {
                wakeSignalSent = true;
                outputLock.Lock();
                cout << indent << "Baby eagle " << eagleID << " sees all feeding pots are empty and wakes up the mother." << endl;
                cout << "Mother eagle is awoken by baby eagle " << eagleID << " and starts preparing food." << endl;
                outputLock.Unlock();
                motherWakeup.Signal();
            }
            wakeSignalLock.Unlock();
            potLock.Unlock();
            feedingPots.Wait();
            if (allFeedingsComplete) {
                feedingPots.Signal();
                break;
            }
        } else {
            availablePots --;
            potLock.Unlock();
            feedingPots.Wait();
        }
        outputLock.Lock();
        cout << indent << "Baby eagle " << eagleID << " is ready to eat!" << endl;
        outputLock.Unlock();
        outputLock.Lock();
        cout << indent << "Baby eagle " << eagleID << " is eating using a feeding pot." << endl;
        outputLock.Unlock();
        Delay();
        outputLock.Lock();
        cout << indent << "Baby eagle " << eagleID << " finishes eating." << endl;
        outputLock.Unlock();
        potLock.Lock();
        if (availablePots == 0 && ! allFeedingsComplete) {
            wakeSignalLock.Lock();
            wakeSignalSent = false;
            wakeSignalLock.Unlock();
        }
        potLock.Unlock();
    }
    outputLock.Lock();
    cout << indent << "Baby eagle " << eagleID << " exits." << endl;
    outputLock.Unlock();
}
