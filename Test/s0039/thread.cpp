#include "thread.h"
#include <cmath>
#include <stdlib.h>
eagle::eagle(int procNum, int numBowls, int rounds, int * openBowls, int * filledBowls, Mutex * oBowlsLock, Mutex * fBowlsLock, Semaphore * wakeSignal, Mutex * printLock, int * currentRound) {
    this->procNum = procNum;
    this->bowls = numBowls;
    this->rounds = rounds;
    this->openBowls = openBowls;
    this->filledBowls = filledBowls;
    this->oBowlsLock = oBowlsLock;
    this->fBowlsLock = fBowlsLock;
    this->wakeSignal = wakeSignal;
    this->printLock = printLock;
    this->currentRound = currentRound;
    this->end = 0;
}

void goto_sleep(Semaphore * wakeSignal) {
    wakeSignal->Wait();
}

void food_ready(int * filledBowls, int numBowls) {
    * filledBowls = numBowls;
}

void eagle::ready_to_eat(int * openBowls, int * filledBowls, Mutex * oBowlsLock, Mutex * fBowlsLock, Semaphore * wakeSignal, Mutex * printLock) {
    oBowlsLock->Lock();
    while (* openBowls + * filledBowls <= this->bowls) {
        oBowlsLock->Unlock();
        for (int i = 0; i<rand() % 5; i ++) {
            Delay();
        }
        oBowlsLock->Lock();
        if (* openBowls == this->bowls && * filledBowls == 0) {
            break;
        }
    }
    if (* filledBowls <= 0 && this->rounds <= *(this->currentRound)) {
        this->end = 1;
        oBowlsLock->Unlock();
        return;
    }
    if (* filledBowls <= 0) {
        this->printLock->Lock();
        cout << this->spacing << "Baby eagle " << this->procNum << " sees all feeding pots are empty and wakes up the mother.\n";
        this->printLock->Unlock();
        wakeSignal->Signal();
        while (* filledBowls <= 0) {
            for (int i = 0; i<rand() % 12; i ++) {
                Delay();
            }
        }
    }
    * openBowls = * openBowls - 1;
    this->printLock->Lock();
    cout << this->spacing << "Baby eagle " << this->procNum << " is eating using feeding pot " <<(*(this->openBowls) + *(this->filledBowls) - this->bowls + 1) << ".\n";
    this->printLock->Unlock();
    oBowlsLock->Unlock();
}

void finish_eating(int * openBowls, int * filledBowls, Mutex * oBowlsLock, Mutex * fBowlsLock) {
    fBowlsLock->Lock();
    oBowlsLock->Lock();
    * filledBowls = * filledBowls - 1;
    * openBowls = * openBowls + 1;
    fBowlsLock->Unlock();
    oBowlsLock->Unlock();
}

void eagle::ThreadFunc() {
    Thread::ThreadFunc();
    char spacingTmp[this->procNum + 1];
    for (int i = 0; i<this->procNum; i ++) {
        spacingTmp[i] = ' ';
    }
    spacingTmp[this->procNum] = '\0';
    this->spacing = spacingTmp;
    if (this->procNum == 0) {
        this->printLock->Lock();
        cout << "Mother eagle started.\n";
        this->printLock->Unlock();
        while (* currentRound<this->rounds) {
            this->printLock->Lock();
            cout << "Mother eagle takes a nap.\n";
            this->printLock->Unlock();
            goto_sleep(this->wakeSignal);
            this->printLock->Lock();
            cout << "Mother eagle is awoke and starts preparing food.\n";
            this->printLock->Unlock();
            for (int i = 0; i<rand() % 3; i ++) {
                Delay();
            }
            this->printLock->Lock();
            cout << "Mother eagle says \"feeding (" <<((* currentRound) + 1) << ")\".\n";
            this->printLock->Unlock();
            food_ready(this->filledBowls, this->bowls);
            *(this->currentRound) += 1;
            for (int i = 0; i<rand() % 3; i ++) {
                Delay();
            }
        }
    } else {
        this->printLock->Lock();
        cout << this->spacing << "Baby eagle " << this->procNum << " started.\n";
        this->printLock->Unlock();
        while (1) {
            for (int i = 0; i<rand() % 3; i ++) {
                Delay();
            }
            this->printLock->Lock();
            cout << this->spacing << "Baby eagle " << this->procNum << " is ready to eat.\n";
            this->printLock->Unlock();
            ready_to_eat(this->openBowls, this->filledBowls, this->oBowlsLock, this->fBowlsLock, this->wakeSignal, this->printLock);
            if (this->end) {
                break;
            }
            for (int i = 0; i<rand() % 3; i ++) {
                Delay();
            }
            this->printLock->Lock();
            cout << this->spacing << "Baby eagle " << this->procNum << " finishes eating.\n";
            this->printLock->Unlock();
            finish_eating(this->openBowls, this->filledBowls, this->oBowlsLock, this->fBowlsLock);
            this->oBowlsLock->Lock();
            if (* openBowls + * filledBowls <= this->bowls && this->rounds <= *(this->currentRound)) {
                this->oBowlsLock->Unlock();
                break;
            }
            this->oBowlsLock->Unlock();
        }
    }
    Exit();
}
