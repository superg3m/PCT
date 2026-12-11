#include <stdio.h>
#include "thread.h"
#include <math.h>
#ifndef PRINTBUFFER
#define PRINTBUFFER write(1, this->buf, this->charsToPrint)
#endif
#ifndef DELAYRANDOM
#define DELAYRANDOM for(int i = 0; i < ( (rand())/(RAND_MAX/20)) ; i++) { Delay(); }
#endif
using namespace std;
MotherThread::MotherThread(int PotsToFill, int TimesToFeed) :potsToFill(PotsToFill), timesToFeed(TimesToFeed) {
    timesFilled = 0;
    isRetTime = 0;
}

void MotherThread::ThreadFunc() {
    Thread::ThreadFunc();
    this->charsToPrint = sprintf(this->buf, "Mother eagle started.\n");
    PRINTBUFFER;
    while (! this->isRetTime) {
        this->goto_sleep();
        DELAYRANDOM;
        this->food_ready();
        DELAYRANDOM;
    }
    int totalBeaksFed = this->potsToFill *(this->timesFilled - 1);
    for (int i = 0; i < totalBeaksFed; i ++) {
        retirementLock->Wait();
    }
    Exit();
}

void MotherThread::goto_sleep() {
    if (wakingBaby != 0) {
        wakingBaby = 0;
        waitForMother->Unlock();
    }
    this->charsToPrint = sprintf(this->buf, "Mother eagle takes a nap.\n");
    PRINTBUFFER;
    wakeMother->Wait();
}

void MotherThread::food_ready() {
    this->timesFilled ++;
    this->isRetTime = this->timesFilled > this->timesToFeed;
    if (this->isRetTime) {
        return;
    }
    this->charsToPrint = sprintf(this->buf, "Mother eagle is awoke by baby eagle number %d and starts preparing food\n", wakingBaby);
    PRINTBUFFER;
    fullPots = this->potsToFill;
    for (int i = 0; i < this->potsToFill; i ++) {
        pots->Signal();
    }
    this->charsToPrint = sprintf(this->buf, "Mother eagle says \"Feeding (%d)\"\n", this->timesFilled);
    PRINTBUFFER;
}

BabyThread::BabyThread(int Id) :id(Id) {
    int dcdn = 0;
}

void BabyThread::finish_eating() {
    this->charsToPrint = sprintf(this->buf, " ");
    for (int i = 1; i < this->id; i ++) {
        this->charsToPrint += sprintf((this->buf + this->charsToPrint), " ");
    }
    this->charsToPrint += sprintf((this->buf + this->charsToPrint), "Baby eagle %d finishes eating.\n", this->id);
    PRINTBUFFER;
    retirementLock->Signal();
}

void BabyThread::ready_to_eat() {
    this->charsToPrint = sprintf(this->buf, " ");
    for (int i = 1; i <this->id; i ++) {
        this->charsToPrint += sprintf((this->buf + this->charsToPrint), " ");
    }
    this->charsToPrint += sprintf((this->buf + this->charsToPrint), "Baby eagle %d is ready to eat.\n", this->id);
    PRINTBUFFER;
    wannaCallMother->Lock();
    if (0 == fullPots) {
        fullPots --;
        wakingBaby = this->id;
        this->charsToPrint = sprintf(this->buf, " ");
        for (int i = 1; i <this->id; i ++) {
            this->charsToPrint += sprintf((this->buf + this->charsToPrint), " ");
        }
        wakeMother->Signal();
        this->charsToPrint += sprintf((this->buf + this->charsToPrint), "Baby eagle %d sees all the feeding pots are empty and wakes up mother.\n", this->id);
        PRINTBUFFER;
        waitForMother->Lock();
    }
    pots->Wait();
    this->charsToPrint = sprintf(this->buf, " ");
    for (int i = 1; i <this->id; i ++) {
        this->charsToPrint += sprintf((this->buf + this->charsToPrint), " ");
    }
    this->charsToPrint += sprintf((this->buf + this->charsToPrint), "Baby eagle %d is eating using feeding pot %d.\n", this->id, fullPots);
    PRINTBUFFER;
    fullPots --;
    wannaCallMother->Unlock();
}

void BabyThread::ThreadFunc() {
    Thread::ThreadFunc();
    this->charsToPrint = sprintf(this->buf, "Baby eagle %d started.\n", this->id);
    PRINTBUFFER;
    while (1) {
        DELAYRANDOM;
        this->ready_to_eat();
        DELAYRANDOM;
        this->finish_eating();
    }
    Exit();
}
