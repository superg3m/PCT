#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <iostream>
#include <sstream>
#include "thread.h"
using namespace std;
void retireBabies(int totalBabies, int feedCount);
int requestToEat(int babyId);
void finishEating(int babyId);
void motherNap();
void prepareFood(int pots, int babies, int maxFeeds, int * feedCounter);
int currentlyEating = 0;
int totalPots = 0;
int notifierBabyId = 0;
bool isRetired = false;
int availablePots = 0;
Semaphore AllPotsEmpty("AllPotsEmpty", 1);
Semaphore FoodReady("FoodReady", 0);
Semaphore MotherSleep("MotherSleep", 0);
Mutex CounterMutex("CounterMutex");
BabyThread::BabyThread(int id) {
    std::ostringstream message;
    message << std::string(id, ' ') << "Baby eagle " << id << " has joined the nest.\n";
    std::string output = message.str();
    write(1, output.c_str(), output.size());
    babyId = id;
    ThreadName.seekp(0, std::ios::beg);
    ThreadName << "Baby_" << babyId;
}

void BabyThread::ThreadFunc() {
    Thread::ThreadFunc();
    while (true) {
        Delay();
        if (requestToEat(babyId) == 1) Exit();
        Delay();
        finishEating(babyId);
    }
}

MotherThread::MotherThread(int pots, int babies, int maxFeeds) {
    maxFeedCycles = maxFeeds;
    totalPots = pots;
    totalBabies = babies;
    currentFeedCount = 0;
    std::ostringstream message;
    message << "The Mother eagle is ready to care for her " << babies << " baby eagles, with " << pots << " feeding pots available.\n";
    std::string output = message.str();
    write(1, output.c_str(), output.size());
    ThreadName.seekp(0, std::ios::beg);
    ThreadName << "Mother";
}

void MotherThread::ThreadFunc() {
    Thread::ThreadFunc();
    while (currentFeedCount < maxFeedCycles) {
        motherNap();
        Delay();
        prepareFood(totalPots, totalBabies, maxFeedCycles, & currentFeedCount);
        Delay();
    }
    Exit();
}

int requestToEat(int babyId) {
    auto logIndentedMessage =[babyId](const std::string & action) {
        std::string output = std::string(babyId, ' ') + "Baby eagle " + std::to_string(babyId) + action + "\n";
        write(1, output.c_str(), output.size());
    };
    logIndentedMessage(" is ready to eat.");
    while (true) {
        CounterMutex.Lock();
        if (availablePots > 0) {
            availablePots --;
            currentlyEating ++;
            logIndentedMessage(" is eating from pot " + std::to_string(totalPots - availablePots) + ".");
            CounterMutex.Unlock();
            return 0;
        }
        if (notifierBabyId == 0 && ! isRetired) {
            notifierBabyId = babyId;
            CounterMutex.Unlock();
            AllPotsEmpty.Wait();
            logIndentedMessage(" wakes up the mother.");
            MotherSleep.Signal();
        } else if (isRetired) {
            CounterMutex.Unlock();
            return 1;
        } else {
            CounterMutex.Unlock();
            FoodReady.Wait();
        }
    }
}

void prepareFood(int pots, int babies, int maxFeeds, int * feedCounter) {
    auto logMessage =[](const std::string & action, int feedCycle) {
        std::string output = "Mother eagle says \"" + action + " (" + std::to_string(feedCycle) + ")\"\n";
        write(1, output.c_str(), output.size());
    };
    CounterMutex.Lock();
    availablePots = pots;
    if (totalPots == 0) {
        totalPots = pots;
    }
    for (int i = 0; i < pots; ++ i) {
        FoodReady.Signal();
    }
    (* feedCounter) ++;
    logMessage("Feeding cycle", * feedCounter);
    if (* feedCounter == maxFeeds) {
        notifierBabyId = - 1;
        isRetired = true;
        CounterMutex.Unlock();
        retireBabies(babies, * feedCounter);
    } else {
        notifierBabyId = 0;
        CounterMutex.Unlock();
    }
}

void finishEating(int babyId) {
    auto logMessage =[](int id, const std::string & message) {
        std::string output = std::string(id, ' ') + "Baby eagle " + std::to_string(id) + message + "\n";
        write(1, output.c_str(), output.size());
    };
    logMessage(babyId, " has finished eating.");
    CounterMutex.Lock();
    currentlyEating --;
    if (currentlyEating == 0 && availablePots == 0) {
        AllPotsEmpty.Signal();
    }
    CounterMutex.Unlock();
}

void motherNap() {
    auto logMessage =[](const std::string & message) {
        write(1, message.c_str(), message.size());
    };
    logMessage("Mother eagle is sleeping.\n");
    MotherSleep.Wait();
    CounterMutex.Lock();
    auto wakeMessage = "Mother eagle wakes up, notified by baby " + std::to_string(notifierBabyId) + ", and starts preparing food.\n";
    CounterMutex.Unlock();
    logMessage(wakeMessage);
}

void retireBabies(int totalBabies, int feedCount) {
    AllPotsEmpty.Wait();
    for (int i = 0; i < totalBabies; ++ i) {
        FoodReady.Signal();
    }
}
