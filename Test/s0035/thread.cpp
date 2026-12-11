#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>
#include "thread.h"
MotherEagle::MotherEagle(int f) : feed(f) {
}

BabyEagle::BabyEagle(int n) : num(n) {
}

void MotherEagle::printWrap(char buf[100]) {
    write(1, buf, strlen(buf));
}

void MotherEagle::goto_sleep(void) {
    sprintf(buf, "Mother eagle takes a nap.\n");
    printWrap(buf);
    WakeMom->Wait();
}

void MotherEagle::food_ready(void) {
    potCount = feedPots;
    sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", i + 1);
    printWrap(buf);
    for (k = 0; k < feedPots; k ++) {
        PotsAvailable->Signal();
    }
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    sprintf(buf, "Mother eagle started.\n");
    printWrap(buf);
    int r;
    for (i = 0; i < feed; i ++) {
        goto_sleep();
        srand(time(NULL) + i);
        r = rand() % 10;
        for (k = 0; k < r; k ++) {
            Delay();
        }
        food_ready();
        srand(time(NULL) + i + 1);
        r = rand() % 10;
        for (k = 0; k < r; k ++) {
            Delay();
        }
    }
    momDone = 1;
    for (int j = 0; j < babyEag; j ++) {
        PotsAvailable->Signal();
    }
    for (int i = 0; i < babyEag; i ++) {
        BabyExit->Wait();
    }
    sprintf(buf, "Mother eagle retires after serving %d feedings. Game is over!!!\n", feed);
    printWrap(buf);
}

void BabyEagle::printWrap(char buf[100]) {
    write(1, buf, strlen(buf));
}

void BabyEagle::ready_to_eat(void) {
    char space = ' ';
    while (true) {
        PotMutex->Wait();
        if (momDone && potCount == 0) {
            PotMutex->Signal();
            sprintf(buf, "%*c Baby eagle %d notices mother eagle has retired and exits.\n", num - 1, space, num);
            printWrap(buf);
            BabyExit->Signal();
            Exit();
        }
        if (potCount > 0) {
            potCount --;
            int potNumber = potCount + 1;
            PotMutex->Signal();
            sprintf(buf, "%*c Baby eagle %d is eating using feeding pot %d.\n", num - 1, space, num, potNumber);
            printWrap(buf);
            break;
        } else {
            PotMutex->Signal();
            sprintf(buf, "%*c Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", num - 1, space, num);
            printWrap(buf);
            WakeMom->Signal();
            PotsAvailable->Wait();
        }
    }
}

void BabyEagle::finish_eating(void) {
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char space = ' ';
    int r;
    sprintf(buf, "%*c Baby eagle %d started.\n", num - 1, space, num);
    printWrap(buf);
    while (true) {
        srand(time(NULL) + num);
        r = rand() % 10;
        for (k = 0; k < r; k ++) {
            Delay();
        }
        sprintf(buf, "%*c Baby eagle %d ready to eat.\n", num - 1, space, num);
        printWrap(buf);
        ready_to_eat();
        srand(time(NULL) + num + 1);
        r = rand() % 10;
        for (k = 0; k < r; k ++) {
            Delay();
        }
        sprintf(buf, "%*c Baby eagle %d finishes eating.\n", num - 1, space, num);
        printWrap(buf);
        if (momDone) {
            sprintf(buf, "%*c Baby eagle %d notices mother eagle has retired and exits.\n", num - 1, space, num);
            printWrap(buf);
            BabyExit->Signal();
            break;
        }
    }
    this->Exit();
}
