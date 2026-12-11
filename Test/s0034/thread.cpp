#include "thread.h"
#include <iostream>
#include <cstdlib>
Baby::Baby(int id, int pot_count, int * pots, Semaphore * * potsems, Semaphore * mutex, Semaphore * baby_go, Semaphore * mother_go, int * signal_id, Semaphore * iom) :id(id), c(pot_count), pots(pots), potsems(potsems), mutex(mutex), baby_go(baby_go), mother_go(mother_go), signal_id(signal_id), iom(iom) {
    space = "";
    for (int i = 0; i <= id; i ++) {
        space = space + " ";
    }
}

void Baby::ThreadFunc() {
    Thread::ThreadFunc();
    iom->Wait();
    cout << space << "Baby " << id << " has started.\n";
    iom->Signal();
    while (1) {
        Delay(rand() % 100 + 50);
        ready_to_eat();
        mutex->Wait();
        pot = - 1;
        int starti = rand() % c;
        for (int i = 0; i < c; i ++) {
            int tempi =(starti + i) % c;
            if (pots[tempi] == 1) {
                pot = tempi;
                break;
            }
        }
        if (pot == - 1) {
            iom->Wait();
            cout << space << "Baby eagle " << id << " sees all pots empty, wakes up mother.\n";
            iom->Signal();
            * signal_id = id;
            mother_go->Signal();
            baby_go->Wait();
            pot = 0;
        }
        if (pots[pot] == 0) {
            iom->Wait();
            cout << "ERROR: Baby eagle's food was stolen!\n";
            exit(1);
        }
        potsems[pot]->Wait();
        pots[pot] = 0;
        mutex->Signal();
        iom->Wait();
        cout << space << "Baby eagle " << id << " is using feeding pot " << pot << ".\n";
        iom->Signal();
        Delay(rand() % 100 + 50);
        finish_eating();
        potsems[pot]->Signal();
    }
    Exit();
}

void Baby::ready_to_eat() {
    iom->Wait();
    cout << space << "Baby " << id << " is ready to eat.\n";
    iom->Signal();
}

void Baby::finish_eating() {
    iom->Wait();
    cout << space << "Baby " << id << " finishes eating.\n";
    iom->Signal();
}

Mother::Mother(int feedings, int pot_count, int * pots, Semaphore * * potsems, Semaphore * mutex, Semaphore * baby_go, Semaphore * mother_go, int * baby_id, Semaphore * iom) :f(feedings), c(pot_count), pots(pots), potsems(potsems), mutex(mutex), baby_go(baby_go), mother_go(mother_go), baby_id(baby_id), iom(iom) {
}

void Mother::ThreadFunc() {
    Thread::ThreadFunc();
    iom->Wait();
    cout << "Mother eagle has started.\n";
    iom->Signal();
    for (int i = 0; i <= f; i ++) {
        goto_sleep();
        if (i == f) {
            break;
        }
        iom->Wait();
        cout << "Mother eagle is awoke by baby eagle " << * baby_id << " and starts preparing food.\n";
        iom->Signal();
        for (int p = 0; p < c; p ++) {
            potsems[p]->Wait();
            pots[p] = 1;
            potsems[p]->Signal();
        }
        Delay(rand() % 300 + 100);
        food_ready(i + 1);
    }
    for (int i = 0; i < c; i ++) {
        potsems[i]->Wait();
    }
    iom->Wait();
    cout << "Mother eagle retires after " << f << " feedings. Game ends!\n";
    Exit();
}

void Mother::goto_sleep() {
    iom->Wait();
    cout << "Mother eagle takes a nap.\n";
    iom->Signal();
    mother_go->Wait();
}

void Mother::food_ready(int n) {
    iom->Wait();
    cout << "Mother eagle says \"Feeding (" << n << ")\"\n";
    iom->Signal();
    baby_go->Signal();
}
