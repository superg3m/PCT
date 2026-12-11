#include <iostream>
#include <sstream>
#include <bits/stdc++.h>
using namespace std;
#include "thread.h"
#include <ThreadClass.h>
static Mutex PotLock("PotLock");
static Semaphore Check("Check", 0);
static Semaphore Pots("Pots", 0);
static Semaphore Feeding("Feeding", 0);
static Semaphore Done("Done", 1);
static int pot = 0;
static int wake = - 1;
static int done = 0;
static int final = 0;
int babyThread::ready_to_eat() {
    if (final == 0) {
        for (int i = 0; i < num; i ++) buf << " ";
        buf << "Baby eagle " << num << " is ready to eat!" << endl;
        cout << buf.str();
        buf.str("");
    }
    Check.Wait();
    if (pot == 0) {
        wake = num;
        for (int i = 0; i < num; i ++) buf << " ";
        buf << "Baby eagle " << num << " sees all feeding pots are empty and wakes up mother." << endl;
        cout << buf.str();
        buf.str("");
        Feeding.Signal();
    }
    Pots.Wait();
    PotLock.Lock();
    int temp = pot;
    pot --;
    PotLock.Unlock();
    return temp;
}

void babyThread::finish_eating() {
    PotLock.Lock();
    done ++;
    if (done == m) {
        Done.Signal();
    }
    PotLock.Unlock();
    for (int i = 0; i < num; i ++) buf << " ";
    buf << "Baby eagle " << num << " finishes eating." << endl;
    cout << buf.str();
    buf.str("");
}

void babyThread::ThreadFunc() {
    Thread::ThreadFunc();
    srand(time(0));
    int delay;
    for (int i = 0; i < num; i ++) buf << " ";
    buf << "Baby eagle " << num << " started." << endl;
    cout << buf.str();
    buf.str("");
    while (1 == 1) {
        delay = rand() % 100;
        for (int i = 0; i < delay; i ++) Delay();
        int potNum = ready_to_eat();
        for (int i = 0; i < num; i ++) buf << " ";
        buf << "Baby eagle " << num << " is eating using feeding pot " << potNum << "." << endl;
        cout << buf.str();
        buf.str("");
        delay = rand() % 100;
        for (int i = 0; i < delay; i ++) Delay();
        finish_eating();
        delay = rand() % 100;
        for (int i = 0; i < delay; i ++) Delay();
    }
    Exit();
}

void motherThread::goto_sleep() {
    buf << "Mother eagle takes a nap." << endl;
    cout << buf.str();
    buf.str("");
    Done.Wait();
    if (currFeed == feedings) {
        final = 1;
        buf << "Mother eagle retires after serving " << currFeed << " feedings. Game is over!!!" << endl;
        cout << buf.str();
        buf.str("");
        Exit();
    }
    Check.Signal();
    Feeding.Wait();
    buf << "Mother eagle is awoke by baby eagle " << wake << " and starts preparing food." << endl;
    cout << buf.str();
    buf.str("");
}

void motherThread::food_ready() {
    PotLock.Lock();
    pot = m;
    done = 0;
    PotLock.Unlock();
    currFeed ++;
    buf << "Mother eagle says \"Feeding (" << currFeed << ")\"" << endl;
    cout << buf.str();
    buf.str("");
    for (int i = 0; i < m; i ++) {
        Pots.Signal();
    }
    for (int i = 0; i < m - 1; i ++) {
        Check.Signal();
    }
}

void motherThread::ThreadFunc() {
    Thread::ThreadFunc();
    srand(time(0));
    int delay;
    buf << "Mother eagle started." << endl;
    cout << buf.str();
    buf.str("");
    while (1 == 1) {
        goto_sleep();
        delay = rand() % 100;
        for (int i = 0; i < delay; i ++) Delay();
        food_ready();
        delay = rand() % 100;
        for (int i = 0; i < delay; i ++) Delay();
    }
    Exit();
}

#include "thread.h"
