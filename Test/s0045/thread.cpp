#include "thread.h"
#include <iostream>
#include <sstream>
MotherEagle::MotherEagle(int m, int t, int n, Semaphore * potsEmpty, Semaphore * wakeupMother, Mutex * lock, int * portions, bool * motherIsSleeping, bool * gameOver, int * waitingBabies, int * waitingBabiesCount, Mutex * outputLock) : m(m), t(t), n(n), currentFeeding(0), potsEmpty(potsEmpty), wakeupMother(wakeupMother), lock(lock), portions(portions), motherIsSleeping(motherIsSleeping), gameOver(gameOver), waitingBabies(waitingBabies), waitingBabiesCount(waitingBabiesCount), outputLock(outputLock) {
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    outputLock->Lock();
    std::cout << "Mother eagle started." << std::endl;
    outputLock->Unlock();
    while (currentFeeding < t) {
        outputLock->Lock();
        std::cout << "Mother eagle takes a nap." << std::endl;
        outputLock->Unlock();
        wakeupMother->Wait();
        int babyID;
        lock->Lock();
        babyID = * waitingBabies;
        lock->Unlock();
        std::stringstream ss;
        ss << "Mother eagle is awoke by baby eagle " << babyID << " and starts preparing food." << std::endl;
        outputLock->Lock();
        std::cout << ss.str();
        outputLock->Unlock();
        Delay();
        lock->Lock();
        * portions = m;
        * motherIsSleeping = true;
        lock->Unlock();
        ss.str("");
        ss << "Mother eagle says \"Feeding (" << currentFeeding + 1 << ")\"" << std::endl;
        outputLock->Lock();
        std::cout << ss.str();
        outputLock->Unlock();
        currentFeeding ++;
        lock->Lock();
        int babiesToSignal = * waitingBabiesCount;
        lock->Unlock();
        for (int i = 0; i < babiesToSignal; ++ i) {
            potsEmpty->Signal();
        }
    }
    lock->Lock();
    while (* portions > 0) {
        lock->Unlock();
        Delay();
        lock->Lock();
    }
    * gameOver = true;
    int babiesToSignal = * waitingBabiesCount;
    lock->Unlock();
    for (int i = 0; i < babiesToSignal; ++ i) {
        potsEmpty->Signal();
    }
    Delay();
    outputLock->Lock();
    std::cout << "Mother eagle retires after serving " << t << " feedings. Game ends!!!" << std::endl;
    outputLock->Unlock();
}

BabyEagle::BabyEagle(int id, int m, Semaphore * potsEmpty, Semaphore * wakeupMother, Semaphore * potsAvailable, Mutex * lock, int * portions, bool * motherIsSleeping, bool * gameOver, int * waitingBabies, int * waitingBabiesCount, bool * potsInUse, Mutex * outputLock) : id(id), m(m), potsEmpty(potsEmpty), wakeupMother(wakeupMother), potsAvailable(potsAvailable), lock(lock), portions(portions), motherIsSleeping(motherIsSleeping), gameOver(gameOver), waitingBabies(waitingBabies), waitingBabiesCount(waitingBabiesCount), potsInUse(potsInUse), outputLock(outputLock) {
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    std::string indent(id, ' ');
    std::stringstream ss;
    ss << indent << "Baby eagle " << id << " started." << std::endl;
    outputLock->Lock();
    std::cout << ss.str();
    outputLock->Unlock();
    while (true) {
        Delay();
        lock->Lock();
        if (* gameOver) {
            lock->Unlock();
            break;
        }
        lock->Unlock();
        ss.str("");
        ss << indent << "Baby eagle " << id << " is ready to eat." << std::endl;
        outputLock->Lock();
        std::cout << ss.str();
        outputLock->Unlock();
        lock->Lock();
        if (* gameOver) {
            lock->Unlock();
            break;
        }
        if (* portions > 0) {
            (* portions) --;
            if (* portions == 0) {
                if (* motherIsSleeping) {
                    * motherIsSleeping = false;
                    * waitingBabies = id;
                    ss.str("");
                    ss << indent << "Baby eagle " << id << " finishes the food and wakes up the mother." << std::endl;
                    outputLock->Lock();
                    std::cout << ss.str();
                    outputLock->Unlock();
                    wakeupMother->Signal();
                }
            }
            lock->Unlock();
            potsAvailable->Wait();
            lock->Lock();
            int potNumber = - 1;
            for (int i = 0; i < m; ++ i) {
                if (! potsInUse[i]) {
                    potsInUse[i] = true;
                    potNumber = i + 1;
                    break;
                }
            }
            lock->Unlock();
            ss.str("");
            ss << indent << "Baby eagle " << id << " is eating using feeding pot " << potNumber << "." << std::endl;
            outputLock->Lock();
            std::cout << ss.str();
            outputLock->Unlock();
            Delay();
            ss.str("");
            ss << indent << "Baby eagle " << id << " finishes eating." << std::endl;
            outputLock->Lock();
            std::cout << ss.str();
            outputLock->Unlock();
            lock->Lock();
            potsInUse[potNumber - 1] = false;
            lock->Unlock();
            potsAvailable->Signal();
        } else {
            if (* motherIsSleeping) {
                * motherIsSleeping = false;
                * waitingBabies = id;
                ss.str("");
                ss << indent << "Baby eagle " << id << " sees all feeding pots are empty and wakes up the mother." << std::endl;
                outputLock->Lock();
                std::cout << ss.str();
                outputLock->Unlock();
                wakeupMother->Signal();
            } else {
                ss.str("");
                ss << indent << "Baby eagle " << id << " sees all feeding pots are empty and waits." << std::endl;
                outputLock->Lock();
                std::cout << ss.str();
                outputLock->Unlock();
            }
            (* waitingBabiesCount) ++;
            lock->Unlock();
            potsEmpty->Wait();
            lock->Lock();
            (* waitingBabiesCount) --;
            if (* gameOver) {
                lock->Unlock();
                break;
            }
            lock->Unlock();
        }
    }
    lock->Lock();
    bool isGameOver = * gameOver;
    lock->Unlock();
    if (! isGameOver) {
        ss.str("");
        ss << indent << "Baby eagle " << id << " is leaving." << std::endl;
        outputLock->Lock();
        std::cout << ss.str();
        outputLock->Unlock();
    }
}
