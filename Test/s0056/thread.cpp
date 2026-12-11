#include <ThreadClass.h>
#include "thread.h"
#include <cstring>
using namespace std;
BabyEagleThread::BabyEagleThread(Semaphore * a, Mutex * b, Semaphore * c, Semaphore * d, int * e, int f, bool * g, int * h, Semaphore * i) :potLimit(a), eat(b), wakeMom(c), potsEmpty(d), numFilled(e), id(f), doneFeeding(g), babiesExited(h), momDone(i) {
    ThreadName.seekp(0, ios::beg);
}

void BabyEagleThread::ThreadFunc() {
    while (true) {
        Delay();
        ready_to_eat();
        Delay();
        finished_eating();
    }
}

void BabyEagleThread::ready_to_eat() {
    char buffer[300];
    int len;
    len = 0;
    for (int i = 0; i<id; i ++) len += sprintf(buffer + len, " ");
    sprintf(buffer + len, "Baby eagle %d is ready to eat.\n", id);
    write(1, buffer, strlen(buffer));
    potLimit->Wait();
    eat->Lock();
    if (* doneFeeding && * numFilled == 0) {
        (* babiesExited) ++;
        eat->Unlock();
        potLimit->Signal();
        Exit();
    }
    if (* numFilled > 0) {
        len = 0;
        for (int i = 0; i<id; i ++) len += sprintf(buffer + len, " ");
        sprintf(buffer + len, "Baby eagle %d is eating from pot %d. \n", id, * numFilled);
        write(1, buffer, strlen(buffer));
        (* numFilled) --;
    } else {
        len = 0;
        for (int i = 0; i<id; i ++) len += sprintf(buffer + len, " ", id);
        sprintf(buffer + len, "Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", id);
        write(1, buffer, strlen(buffer));
        sprintf(buffer, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", id);
        write(1, buffer, strlen(buffer));
        wakeMom->Signal();
        momDone->Wait();
        len = 0;
        for (int i = 0; i<id; i ++) len += sprintf(buffer + len, " ");
        sprintf(buffer + len, "Baby eagle %d is eating from pot %d.\n", id, * numFilled);
        write(1, buffer, strlen(buffer));
        (* numFilled) --;
    }
    eat->Unlock();
}

void BabyEagleThread::finished_eating() {
    char buffer[300];
    int len = 0;
    for (int i = 0; i<id; i ++) len += sprintf(buffer + len, " ");
    sprintf(buffer + len, "Baby eagle %d has finished eating.\n", id);
    write(1, buffer, strlen(buffer));
    potsEmpty->Signal();
}

MotherEagleThread::MotherEagleThread(Semaphore * a, Semaphore * b, int c, int d, int e, int * f, bool * g, int h, int * i, Semaphore * j, Semaphore * k) :wakeMom(a), potsEmpty(b), numFeedings(c), numPots(d), feedingsCount(e), numFilled(f), doneFeeding(g), numBabies(h), babiesExited(i), potLimit(j), momDone(k) {
    ThreadName.seekp(0, ios::beg);
}

void MotherEagleThread::ThreadFunc() {
    while (feedingsCount < numFeedings) {
        goto_sleep();
        Delay();
        food_ready();
        Delay();
    }
}

void MotherEagleThread::goto_sleep() {
    char buffer[300];
    sprintf(buffer, "Mother eagle takes a nap.\n");
    write(1, buffer, strlen(buffer));
    wakeMom->Wait();
    for (int i = 0; i<numPots; i ++) potsEmpty->Wait();
}

void MotherEagleThread::food_ready() {
    char buffer[300];
    int len = 0;
    * numFilled = numPots;
    feedingsCount ++;
    sprintf(buffer, "Mother eagle says \"Feeding (%d)\"\n", feedingsCount);
    write(1, buffer, strlen(buffer));
    for (int i = 0; i<(* numFilled); i ++) potLimit->Signal();
    momDone->Signal();
    if (feedingsCount == numFeedings) {
        (* doneFeeding) = true;
        while ((* babiesExited) < numBabies) Delay();
        sprintf(buffer, "Mother eagle retires after %d feedings. Game over!!!\n", numFeedings);
        write(1, buffer, strlen(buffer));
        Exit();
    }
}
