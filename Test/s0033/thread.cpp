#include "thread.h"
#include <sstream>
static Semaphore mother_available = Semaphore("mother_available");
static Semaphore mother_waker = Semaphore("mother_waker");
static int waking_tid;
static Semaphore waker_release = Semaphore("waker_release");
static volatile bool feeding_over = false;
void BabyEagleThread::ready_to_eat() {
    stringstream indent;
    stringstream msg;
    for (int i = 0; i < tid; i ++) indent << " ";
    msg << indent.str() << "Baby eagle " << tid << " is ready to eat." << endl;
    cout << msg.str() << flush;
    filled_to_lock.Lock();
    if (filled_to == 0) {
        for (int i = 0; i < m; i ++) in_pots->Wait();
        for (int i = 0; i < m; i ++) in_pots->Signal();
        if (feeding_over) {
            filled_to_lock.Unlock();
            Exit();
        }
        mother_available.Wait();
        msg.str("");
        msg << indent.str() << "Baby eagle " << tid << " sees all feeding pots are empty and wakes up the mother." << endl;
        cout << msg.str() << flush;
        waking_tid = tid;
        mother_waker.Signal();
        waker_release.Wait();
        filled_to = m;
    }
    bowl_num = -- filled_to;
    in_pots->Wait();
    filled_to_lock.Unlock();
    msg.str("");
    msg << indent.str() << "Baby eagle " << tid << " is eating using feeding pot " << bowl_num + 1 << "." << endl;
    cout << msg.str() << flush;
}

void BabyEagleThread::finish_eating() {
    stringstream indent;
    stringstream msg;
    for (int i = 0; i < tid; i ++) indent << " ";
    pots[bowl_num] = false;
    msg << indent.str() << "Baby eagle " << tid << " finishes eating." << endl;
    cout << msg.str() << flush;
    in_pots->Signal();
}

void BabyEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    stringstream indent;
    stringstream msg;
    for (int i = 0; i < tid; i ++) indent << " ";
    msg << indent.str() << "Baby eagle " << tid << " started." << endl;
    cout << msg.str() << flush;
    while (true) {
        for (int i = rand() % 16; i >= 0; i --) Delay();
        ready_to_eat();
        for (int i = rand() % 16; i >= 0; i --) Delay();
        finish_eating();
    }
}

void MotherEagleThread::goto_sleep() {
    stringstream msg;
    cout << "Mother eagle takes a nap.\n";
    mother_available.Signal();
    mother_waker.Wait();
    msg << "Mother eagle is awoken by baby eagle " << waking_tid << " and starts preparing food." << endl;
    cout << msg.str() << flush;
}

void MotherEagleThread::food_ready(int feeding_no) {
    stringstream msg;
    for (int i = 0; i < m; i ++) pots[i] = true;
    msg << "Mother eagle says \"Feeding (" << feeding_no << ")\"" << endl;
    cout << msg.str() << flush;
    if (feeding_no == t) feeding_over = true;
    waker_release.Signal();
}

void MotherEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    cout << "Mother eagle started.\n";
    for (int i = 1; i <= t; i ++) {
        goto_sleep();
        for (int i = rand() % 16; i >= 0; i --) Delay();
        food_ready(i);
        for (int i = rand() % 16; i >= 0; i --) Delay();
    }
    for (int i = 0; i < n; i ++) baby_eagles[i]->Join();
    Exit();
}
