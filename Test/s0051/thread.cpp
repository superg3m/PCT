#include <ThreadClass.h>
#include "thread.h"
#include <iostream>
#include <iomanip>
#include <stdlib.h>
#include <unistd.h>
#include <cmath>
using namespace std;
MotherThread::MotherThread(int new_totalFeedings, int new_numPots, int new_numBabyEagles, int * new_signalingBabyEagle, bool * new_potFull, bool * new_noMoreFeedings, Semaphore * new_wakeUpSemaphore, Semaphore * new_potsRefilledSemaphore, Semaphore * new_babyFinishedSemaphore) {
    totalFeedings = new_totalFeedings;
    numPots = new_numPots;
    numBabyEagles = new_numBabyEagles;
    signalingBabyEagle = new_signalingBabyEagle;
    potFull = new_potFull;
    noMoreFeedings = new_noMoreFeedings;
    wakeUpSemaphore = new_wakeUpSemaphore;
    potsRefilledSemaphore = new_potsRefilledSemaphore;
    babyFinishedSemaphore = new_babyFinishedSemaphore;
    ThreadName.seekp(0, ios::beg);
    ThreadName << "MotherThread()\0";
}

void MotherThread::ThreadFunc() {
    Thread::ThreadFunc();
    stringstream buf;
    buf << "Mother eagle started." << endl;
    cout << buf.str();
    buf.str("");
    for (int i = 1; i <= totalFeedings; i ++) {
        buf << "Mother eagle takes a nap" << endl;
        cout << buf.str();
        buf.str("");
        wakeUpSemaphore->Wait();
        buf << "Mother eagle is awoken by baby eagle " << * signalingBabyEagle << " and starts preparing food." << endl;
        cout << buf.str();
        buf.str("");
        Delay();
        buf << "Mother eagle refills pots (feeding " << i << ")" << endl;
        cout << buf.str();
        buf.str("");
        for (int i = 0; i < numPots; i ++) potFull[i] = true;
        potsRefilledSemaphore->Signal();
        Delay();
    }
    * noMoreFeedings = true;
    for (int i = 0; i < numBabyEagles; i ++) babyFinishedSemaphore->Wait();
    buf << "Mother eagle retires after " << totalFeedings << " feedings. Game over!" << endl;
    cout << buf.str();
    buf.str("");
    Exit();
}

BabyThread::BabyThread(int new_babyNum, int new_numPots, int * new_signalingBabyEagle, bool * new_noMoreFeedings, bool * new_potFull, bool * new_potBeingEatenFrom, Semaphore * new_wakeUpSemaphore, Semaphore * new_potsRefilledSemaphore, Semaphore * new_babyFinishedSemaphore, Mutex * new_checkPotsMutex) {
    babyNum = new_babyNum;
    numPots = new_numPots;
    signalingBabyEagle = new_signalingBabyEagle;
    noMoreFeedings = new_noMoreFeedings;
    potFull = new_potFull;
    potBeingEatenFrom = new_potBeingEatenFrom;
    wakeUpSemaphore = new_wakeUpSemaphore;
    potsRefilledSemaphore = new_potsRefilledSemaphore;
    babyFinishedSemaphore = new_babyFinishedSemaphore;
    checkPotsMutex = new_checkPotsMutex;
    ThreadName.seekp(0, ios::beg);
    ThreadName << "BabyThread(" << babyNum << ")\0";
}

void BabyThread::ThreadFunc() {
    Thread::ThreadFunc();
    stringstream buf;
    reset_buf(& buf);
    buf << "Baby eagle " << babyNum << " started." << endl;
    cout << buf.str();
    reset_buf(& buf);
    status = PLAYING;
    bool shouldLoop = true;
    while (shouldLoop) {
        if (status == PLAYING) {
            Delay();
            status = HUNGRY;
            buf << "Baby eagle " << babyNum << " is ready to eat." << endl;
            cout << buf.str();
            reset_buf(& buf);
        } else if (status == EATING) {
            Delay();
            checkPotsMutex->Lock();
            buf << "Baby eagle " << babyNum << " finishes eating." << endl;
            cout << buf.str();
            reset_buf(& buf);
            potFull[eatingFromPot] = false;
            potBeingEatenFrom[eatingFromPot] = false;
            status = PLAYING;
            checkPotsMutex->Unlock();
        } else if (status == HUNGRY) {
            checkPotsMutex->Lock();
            int emptyPotCount = 0;
            for (int i = 0; i < numPots; i ++) {
                if (potBeingEatenFrom[i]) continue;
                if (potFull[i]) {
                    eatingFromPot = i;
                    potBeingEatenFrom[i] = true;
                    status = EATING;
                    buf << "Baby eagle " << babyNum << " is eating from pot " << i << "." << endl;
                    cout << buf.str();
                    reset_buf(& buf);
                    break;
                } else {
                    emptyPotCount ++;
                    if (emptyPotCount == numPots) {
                        if (* noMoreFeedings) {
                            shouldLoop = false;
                            break;
                        } else {
                            * signalingBabyEagle = babyNum;
                            buf << "Baby eagle " << babyNum << " sees all the pots are empty and wakes up the mother" << endl;
                            cout << buf.str();
                            reset_buf(& buf);
                            wakeUpSemaphore->Signal();
                            potsRefilledSemaphore->Wait();
                        }
                    }
                }
            }
            checkPotsMutex->Unlock();
        }
    }
    buf << "Baby eagle " << babyNum << " exits." << endl;
    cout << buf.str();
    reset_buf(& buf);
    babyFinishedSemaphore->Signal();
    Exit();
}

void BabyThread::reset_buf(stringstream * buf) {
    buf->str("");
    for (int i = 0; i < babyNum; i ++) * buf << " ";
}
