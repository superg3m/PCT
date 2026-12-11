#include "thread.h"
#include <iostream>
using namespace std;
extern int m, t, n, feedingsLeft, potsFilled, emptyPots;
extern bool retired, motherAwake;
extern Semaphore motherSleep, potsAvailable, potsRefilled;
extern Semaphore * feedingPots;
extern Mutex potMutex, motherWakeMutex, printMutex;
MotherEagle::MotherEagle() : Thread("MotherEagle") {
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    printMutex.Lock();
    std::cout << "Mother eagle started." << std::endl;
    printMutex.Unlock();
    while (true) {
        goto_sleep();
        potMutex.Lock();
        if (retired) {
            potMutex.Unlock();
            break;
        }
        potMutex.Unlock();
        Delay();
        potMutex.Lock();
        if (feedingsLeft == 0) {
            retired = true;
            potMutex.Unlock();
            break;
        }
        feedingsLeft --;
        potsFilled = m;
        emptyPots = 0;
        printMutex.Lock();
        std::cout << "Mother eagle says \"Feeding (" <<(t - feedingsLeft) << ")\"" << std::endl;
        printMutex.Unlock();
        for (int i = 0; i < m; ++ i) {
            potsAvailable.Signal();
        }
        potMutex.Unlock();
        for (int i = 0; i < n; ++ i) {
            potsRefilled.Signal();
        }
        Delay();
    }
    printMutex.Lock();
    std::cout << "Mother eagle retires after serving " << t << " feedings. Game is over!!!" << std::endl;
    printMutex.Unlock();
    for (int i = 0; i < n; ++ i) {
        potsRefilled.Signal();
        feedingPots->Signal();
    }
    motherSleep.Signal();
    Exit();
}

void MotherEagle::goto_sleep() {
    printMutex.Lock();
    std::cout << "Mother eagle takes a nap." << std::endl;
    printMutex.Unlock();
    motherSleep.Wait();
}

BabyEagle::BabyEagle(int id) : Thread(("BabyEagle_" + std::to_string(id)).c_str()), id(id) {
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    printMutex.Lock();
    std::cout << std::string(id, ' ') << "Baby eagle " << id << " started." << std::endl;
    printMutex.Unlock();
    while (true) {
        potMutex.Lock();
        if (retired) {
            potMutex.Unlock();
            break;
        }
        potMutex.Unlock();
        Delay();
        ready_to_eat();
        potMutex.Lock();
        if (retired) {
            potMutex.Unlock();
            break;
        }
        potMutex.Unlock();
        Delay();
        finish_eating();
    }
    Exit();
}

void BabyEagle::ready_to_eat() {
    while (true) {
        potMutex.Lock();
        if (retired) {
            potMutex.Unlock();
            return;
        }
        if (potsFilled > 0) {
            potsFilled --;
            potMutex.Unlock();
            feedingPots->Wait();
            if (retired) {
                feedingPots->Signal();
                return;
            }
            printMutex.Lock();
            std::cout << std::string(id, ' ') << "Baby eagle " << id << " is eating using feeding pot." << std::endl;
            printMutex.Unlock();
            break;
        } else {
            potMutex.Unlock();
            motherWakeMutex.Lock();
            if (! motherAwake && ! retired) {
                motherAwake = true;
                printMutex.Lock();
                std::cout << std::string(id, ' ') << "Baby eagle " << id << " sees all feeding pots are empty and wakes up the mother." << std::endl;
                printMutex.Unlock();
                motherSleep.Signal();
            }
            motherWakeMutex.Unlock();
            potsRefilled.Wait();
            if (retired) {
                return;
            }
        }
    }
}

void BabyEagle::finish_eating() {
    printMutex.Lock();
    std::cout << std::string(id, ' ') << "Baby eagle " << id << " finishes eating." << std::endl;
    printMutex.Unlock();
    feedingPots->Signal();
    potMutex.Lock();
    emptyPots ++;
    if (emptyPots == m) {
        emptyPots = 0;
        motherWakeMutex.Lock();
        motherAwake = false;
        motherWakeMutex.Unlock();
    }
    potMutex.Unlock();
}
