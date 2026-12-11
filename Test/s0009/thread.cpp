#include <ThreadClass.h>
#include "thread.h"
#include <iostream>
#include <stdio.h>
#include <cmath>
#include <cstring>
Semaphore s1("potsFull", 0);
Semaphore s2("releaseChildren", 0);
Semaphore s3("nap", 0);
Semaphore s4("eating", 1);
Semaphore s5("potsEmpty", 1);
Semaphore s6("motherDone", 1);
Semaphore s7("childrenDoneEating", 1);
Semaphore s8("motherAsleep", 0);
Semaphore s9("motherRetiring", 0);
Semaphore s10("modificationChildrenEating", 1);
Semaphore s11("accessChildEating", 1);
Semaphore s12("motherDone", 0);
int childrenEating = 0;
int pots = 0;
int potsAvailable = 0;
int motherRetired = 0;
int childNumMotherWakeup = 0;
void ready_to_eat(int childNum, int totalPots) {
    char buffer[256] = {
        0
    };
    for (int i = 0; i < childNum; i ++) {
        strcat(buffer, " ");
    }
    char bufferOut[256] = {
        0
    };
    sprintf(bufferOut, "Baby Eagle %d is ready to eat.\n", childNum);
    strcat(buffer, bufferOut);
    write(1, buffer, strlen(buffer));
    s4.Wait();
    if (potsAvailable == 0) {
        childNumMotherWakeup = childNum;
        s7.Wait();
        s8.Wait();
        char bufferMain[256] = {
            0
        };
        for (int i = 0; i < childNum; i ++) {
            strcat(bufferMain, " ");
        }
        char bufferMainOut[256] = {
            0
        };
        sprintf(bufferMainOut, "No food left, baby eagle %d is waking up mother.\n", childNum);
        strcat(bufferMain, bufferMainOut);
        write(1, bufferMain, strlen(bufferMain));
        s3.Signal();
        s6.Wait();
    }
    s1.Wait();
    s2.Wait();
    s11.Wait();
    childrenEating ++;
    s11.Signal();
    potsAvailable --;
    pots = pots + 1;
    char bufferTwo[256] = {
        0
    };
    for (int i = 0; i < childNum; i ++) {
        strcat(bufferTwo, " ");
    }
    char bufferTwoMain[256] = {
        0
    };
    sprintf(bufferTwoMain, "Baby Eagle %d eating from pot %d.\n", childNum, pots);
    strcat(bufferTwo, bufferTwoMain);
    write(1, bufferTwo, strlen(bufferTwo));
    s4.Signal();
    return;
}

void finished_eating(int childNum) {
    char buffer[256] = {
        0
    };
    for (int i = 0; i < childNum; i ++) {
        strcat(buffer, " ");
    }
    char bufferOut[256] = {
        0
    };
    sprintf(bufferOut, "Baby Eagle %d has finished eating.\n", childNum);
    strcat(buffer, bufferOut);
    write(1, buffer, strlen(buffer));
    s10.Wait();
    s11.Wait();
    childrenEating --;
    s11.Signal();
    if ((childrenEating == 0) &&(potsAvailable == 0)) {
        if ((motherRetired == 1) &&(potsAvailable == 0)) {
            s9.Signal();
        }
        s7.Signal();
    }
    s10.Signal();
    return;
}

BabyEagle::BabyEagle(int childNum, int totalPots) {
    this->childNum = childNum;
    this->totalPots = totalPots;
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buffer[256] = {
        0
    };
    for (int i = 0; i < childNum; i ++) {
        strcat(buffer, " ");
    }
    char bufferMain[256] = {
        0
    };
    sprintf(bufferMain, "Baby Eagle %d Started.\n", childNum);
    strcat(buffer, bufferMain);
    write(1, buffer, strlen(buffer));
    while (1) {
        int ranDelay =(rand() % 4) + 1;
        for (int i = 0; i < ranDelay; i ++) {
            Delay();
        }
        ready_to_eat(childNum, totalPots);
        ranDelay =(rand() % 4) + 1;
        for (int i = 0; i < ranDelay; i ++) {
            Delay();
        }
        finished_eating(childNum);
        if (motherRetired == 1) {
            break;
        }
    }
    Exit();
}

void food_ready(int potFill) {
    for (int i = 0; i < potFill; i ++) {
        s1.Signal();
    }
    return;
}

void go_to_sleep() {
    char * nap = "Mother Eagle is napping.\n";
    write(1, nap, strlen(nap));
    s8.Signal();
    s3.Wait();
    char motherWakes[256];
    sprintf(motherWakes, "Mother eagle is awoken by baby eagle %d and starts preparing food.\n", childNumMotherWakeup);
    write(1, motherWakes, strlen(motherWakes));
    return;
}

MotherEagle::MotherEagle(int feedings, int potFill) {
    this->feedings = feedings;
    this->potFill = potFill;
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char * motherStart = "Mother Eagle Started.\n";
    write(1, motherStart, strlen(motherStart));
    int currentFeed = 1;
    while (currentFeed <= feedings) {
        go_to_sleep();
        int ranDelay =(rand() % 4) + 1;
        for (int i = 0; i < ranDelay; i ++) {
            Delay();
        }
        pots = 0;
        potsAvailable = potFill;
        food_ready(potFill);
        char buffer[256];
        sprintf(buffer, "Feeding %d has started.\n", currentFeed);
        write(1, buffer, strlen(buffer));
        for (int i = 0; i < potFill; i ++) {
            s2.Signal();
        }
        if (feedings == currentFeed) {
            motherRetired = 1;
        }
        s6.Signal();
        ranDelay =(rand() % 4) + 1;
        for (int i = 0; i < ranDelay; i ++) {
            Delay();
        }
        currentFeed ++;
    }
    s9.Wait();
    char done[256];
    sprintf(done, "Mother Eagle is retired after %d rounds of feeding. Game over!!!\n", feedings);
    write(1, done, strlen(done));
    Exit();
}
