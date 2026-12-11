#include "thread.h"
#include <iostream>
#include <stdarg.h>
#include <cstdlib>
void custom_write(int spaceCount, const char * format, ...) {
    char buffer[256];
    for (int i = 0; i < spaceCount; i ++) {
        buffer[i] = ' ';
    }
    va_list args;
    va_start(args, format);
    int length = vsnprintf(buffer + spaceCount, sizeof(buffer) - spaceCount, format, args);
    va_end(args);
    write(1, buffer, spaceCount + length);
}

void BabyEagle::random_delay() {
    int count = rand() % 10;
    for (int i = 0; i < count; i ++) {
        Delay();
    }
}

void MotherEagle::rand_delay() {
    int count = rand() % 10;
    for (int i = 0; i < count; i ++) {
        Delay();
    }
}

int BabyEagle::potsAvailable = 0;
bool BabyEagle::gameOver = false;
static bool motherAwake = false;
int finishedEating = 0;
int MotherEagle::wakingBaby = 0;
Semaphore foodAvailable("FoodAvailable", 0);
Semaphore wakeMother("WakeMother", 0);
Semaphore babiesDone("BabiesDone", 0);
Mutex potMutex("PotMutex");
MotherEagle::MotherEagle(int feedings, int numPots, int numBabies) : totalFeedings(feedings), numPots(numPots), totalBabies(numBabies) {
}

BabyEagle::BabyEagle(int id) : eagleID(id) {
}

void MotherEagle::go_to_sleep() {
    custom_write(0, "Mother eagle takes a nap.\n");
    wakeMother.Wait();
}

void MotherEagle::food_ready(int feeding) {
    potMutex.Lock();
    BabyEagle::potsAvailable = numPots;
    custom_write(0, "Mother eagle says: Feeding (%d)\n", feeding);
    for (int i = 0; i < numPots; i ++) {
        foodAvailable.Signal();
    }
    motherAwake = false;
    if (feeding == totalFeedings) {
        BabyEagle::gameOver = true;
    }
    potMutex.Unlock();
}

void BabyEagle::ready_to_eat() {
    potMutex.Lock();
    if (finishedEating == 0 && ! motherAwake && ! gameOver) {
        motherAwake = true;
        MotherEagle::wakingBaby = eagleID;
        custom_write(eagleID, "Baby eagle %d sees all pots are empty and wakes up the mother.\n", eagleID);
        wakeMother.Signal();
    }
    potMutex.Unlock();
    if (! gameOver) {
        foodAvailable.Wait();
    }
    if (! gameOver) {
        potMutex.Lock();
        potsAvailable --;
        finishedEating ++;
        potMutex.Unlock();
        custom_write(eagleID, "Baby eagle %d is eating using feeding pot %d.\n", eagleID, potsAvailable + 1);
    }
}

void BabyEagle::finish_eating() {
    potMutex.Lock();
    finishedEating --;
    potMutex.Unlock();
    if (gameOver) {
        babiesDone.Signal();
    } else {
        custom_write(eagleID, "Baby eagle %d finishes eating.\n", eagleID);
    }
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    custom_write(0, "Mother eagle started.\n");
    for (int i = 1; i <= totalFeedings; i ++) {
        go_to_sleep();
        custom_write(0, "Mother eagle is awoken by baby eagle %d and starts preparing food.\n", MotherEagle::wakingBaby);
        rand_delay();
        food_ready(i);
        rand_delay();
    }
    for (int i = 0; i < numPots; i ++) {
        babiesDone.Wait();
    }
    custom_write(0, "Mother eagle retires after serving %d feedings. Game is over!!!\n", totalFeedings);
    Exit();
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    custom_write(eagleID, "Baby eagle %d started.\n", eagleID);
    while (! gameOver) {
        custom_write(eagleID, "Baby eagle %d is ready to eat.\n", eagleID);
        random_delay();
        ready_to_eat();
        random_delay();
        finish_eating();
    }
    Exit();
}
