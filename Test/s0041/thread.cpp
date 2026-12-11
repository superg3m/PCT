#include "thread.h"
#include <unistd.h>
Semaphore potAccess("potAccess", 1);
Semaphore wakeMother("wakeMother", 1);
Semaphore motherSleep("motherSleep", 0);
Semaphore foodReady("foodReady", 0);
int activeEaters = 0;
int availablePots = 0;
bool motherWoken = false;
int wakerBabyEagle = - 1;
bool motherRetire = false;
bool final_print = false;
Mutex printMutex;
void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    printIndented("Baby eagle " + std::to_string(id) + " started.");
    while (true) {
        Delay();
        ready_to_eat();
        Delay();
        finish_eating();
    }
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[256];
    int len;
    len = snprintf(buf, sizeof(buf), "Mother eagle started.\n");
    write(1, buf, len);
    for (int i = 0; i < numFeedings; ++ i) {
        goto_sleep();
        Delay();
        potAccess.Wait();
        while (activeEaters > 0) {
            potAccess.Signal();
            Delay();
            potAccess.Wait();
        }
        potAccess.Signal();
        food_ready();
        Delay();
    }
    motherRetire = true;
    potAccess.Wait();
    while (activeEaters > 0) {
        potAccess.Signal();
        Delay();
        potAccess.Wait();
    }
    potAccess.Signal();
    printMutex.Lock();
    final_print = true;
    len = snprintf(buf, sizeof(buf), "Mother eagle retires after serving %d feedings. Game is over!!!\n", numFeedings);
    write(1, buf, len);
    printMutex.Unlock();
}

void BabyEagle::ready_to_eat() {
    printMutex.Lock();
    if (final_print) {
        printMutex.Unlock();
        Exit();
    }
    printIndented("Baby eagle " + std::to_string(id) + " is ready to eat.");
    printMutex.Unlock();
    potAccess.Wait();
    if (availablePots == 0) {
        wakeMother.Wait();
        if (! motherWoken) {
            motherWoken = true;
            wakerBabyEagle = id;
            printMutex.Lock();
            if (! final_print) {
                printIndented("Baby eagle " + std::to_string(id) + " sees all feeding pots are empty and wakes up the mother.");
            }
            printMutex.Unlock();
            motherSleep.Signal();
        }
        wakeMother.Signal();
    } while (availablePots == 0) {
        if (motherRetire) {
            potAccess.Signal();
            Exit();
        }
        potAccess.Signal();
        foodReady.Wait();
        potAccess.Wait();
    }
    availablePots --;
    activeEaters ++;
    printMutex.Lock();
    if (! final_print) {
        printIndented("Baby eagle " + std::to_string(id) + " is eating using feeding pot " + std::to_string(availablePots + 1) + ".");
    }
    printMutex.Unlock();
    potAccess.Signal();
}

void BabyEagle::finish_eating() {
    printMutex.Lock();
    if (! final_print) {
        printIndented("Baby eagle " + std::to_string(id) + " finishes eating.");
    }
    printMutex.Unlock();
    potAccess.Wait();
    activeEaters --;
    potAccess.Signal();
}

void BabyEagle::printIndented(const std::string & message) {
    char printBuf[256];
    int len;
    std::string indent(id, ' ');
    len = snprintf(printBuf, sizeof(printBuf), "%s%s\n", indent.c_str(), message.c_str());
    write(1, printBuf, len);
}

void MotherEagle::goto_sleep() {
    char buf[256];
    int len;
    len = snprintf(buf, sizeof(buf), "Mother eagle takes a nap.\n");
    write(1, buf, len);
    motherSleep.Wait();
}

void MotherEagle::food_ready() {
    char buf[256];
    int len;
    potAccess.Wait();
    len = snprintf(buf, sizeof(buf), "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", wakerBabyEagle);
    write(1, buf, len);
    availablePots = numPots;
    motherWoken = false;
    feedCount ++;
    len = snprintf(buf, sizeof(buf), "Mother eagle says \"Feeding (%d)\"\n", feedCount);
    write(1, buf, len);
    for (int i = 0; i < numPots; ++ i) {
        foodReady.Signal();
    }
    potAccess.Signal();
}
