#include <sstream>
#include <ThreadClass.h>
#include "thread.h"
static int availablePots = 0;
static int fullPots = 0;
static int takenPots = 0;
static int lastTriggered;
static Semaphore MutLock("MLock", 1);
static Semaphore PotLock("Pot", 1);
static Semaphore WaitingToEat("Eats", 1);
static Semaphore Slumber("zzzz", 0);
static Semaphore Consume("Consuming", 0);
BabyThread::BabyThread(int id) {
    ID = id;
}

void BabyThread::ThreadFunc() {
    Thread::ThreadFunc();
    add_spaces();
    buff << "Baby eagle " << ID << " started.\n";
    print_on_cout();
    while (1) {
        Delay();
        ready_to_eat();
        Delay();
        finish_eating();
    }
}

void BabyThread::add_spaces() {
    for (int i = 0; i < ID; i ++) {
        buff << " ";
    }
}

void BabyThread::print_on_cout() {
    cout << buff.str();
    buff.str("");
}

void BabyThread::ready_to_eat() {
    add_spaces();
    buff << "Baby eagle " << ID << " is ready to eat.\n";
    print_on_cout();
    MutLock.Wait();
    if (takenPots >= availablePots || fullPots <= 0) {
        WaitingToEat.Wait();
        add_spaces();
        buff << "Baby eagle " << ID << " sees that all the pots are empty and wakes up the mother.\n";
        print_on_cout();
        lastTriggered = ID;
        Slumber.Signal();
        WaitingToEat.Wait();
    }
    PotLock.Wait();
    if (takenPots <= 0) {
    }
    takenPots ++;
    add_spaces();
    buff << "Baby eagle " << ID << " is eating using pot " << takenPots << ".\n";
    print_on_cout();
    print_on_cout();
    PotLock.Signal();
    MutLock.Signal();
}

void BabyThread::finish_eating() {
    add_spaces();
    buff << "Baby eagle " << ID << " finishes eating.\n";
    print_on_cout();
    PotLock.Wait();
    fullPots --;
    if (fullPots <= 0 && takenPots >= availablePots) {
        WaitingToEat.Signal();
    }
    PotLock.Signal();
}

MamaThread::MamaThread(int totPots, int feedings) {
    Pots = totPots;
    availablePots = totPots;
    Feedings = feedings;
}

void MamaThread::ThreadFunc() {
    Thread::ThreadFunc();
    buff << "Mother eagle started.\n";
    print_on_cout();
    for (int i = 0; i < Feedings; i ++) {
        Delay();
        goto_sleep();
        Delay();
        buff << "Mother eagle says \"Feeding(" << i + 1 << ")\"\n";
        print_on_cout();
        food_ready();
    }
    Slumber.Wait();
    buff << "Mother eagle retires after serving " << Feedings << " feedings. Game ends!!!\n";
    print_on_cout();
}

void MamaThread::print_on_cout() {
    cout << buff.str();
    buff.str("");
}

void MamaThread::goto_sleep() {
    buff << "Mother eagle takes a nap.\n";
    print_on_cout();
    Slumber.Wait();
    buff << "Mother eagle is awoken by " << lastTriggered << " and starts preparing food.\n";
    print_on_cout();
    print_on_cout();
}

void MamaThread::food_ready() {
    fullPots = Pots;
    takenPots = 0;
    WaitingToEat.Signal();
}
