#include <iostream>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "thread.h"
MotherEagle::MotherEagle(int f, int b) : feed(f), babies(b) {
}

void MotherEagle::goto_sleep(void) {
    sprintf(buf, "Mother eagle takes a nap.\n");
    write(1, buf, strlen(buf));
    Mom_Asleep->Signal();
    Wake_Mom->Wait();
    if (i == 0) {
        Wake_Mom->Wait();
    }
    for (j = 0; j < feedPots; j ++) {
        Pot_Empty->Wait();
    }
}

void MotherEagle::food_ready(void) {
    Get_Pot->Wait();
    sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", i + 1);
    write(1, buf, strlen(buf));
    Available_Pots = feedPots;
    for (k = 0; k < feedPots; k ++) {
        Queue->Signal();
    }
    Get_Pot->Signal();
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    sprintf(buf, "Mother eagle started.\n");
    write(1, buf, strlen(buf));
    int r;
    for (i = 0; i < feed; i ++) {
        goto_sleep();
        srand(time(NULL));
        r = rand() % 10;
        for (k = 0; k < r; k ++) {
            Delay();
        }
        food_ready();
        srand(time(NULL));
        r = rand() % 10;
        for (k = 0; k < r; k ++) {
            Delay();
        }
    }
    Done = 1;
    for (j = 0; j < feedPots; j ++) {
        Pot_Empty->Wait();
    }
    Done = 2;
    for (j = 0; j < babies; j ++) {
        Queue->Signal();
        Timeout->Signal();
    }
    sprintf(buf, "Mother eagle retires after serving %d feedings." " Game is over!!!\n", feedings);
    write(1, buf, strlen(buf));
    Exit();
}

BabyEagle::BabyEagle(int n) : num(n) {
}

void BabyEagle::ready_to_eat(void) {
    char space = ' ';
    Queue->Wait();
    if (Done == 2) {
        Exit();
    }
    sprintf(buf, "%*c Baby eagle %d ready to eat.\n", num, space, num);
    write(1, buf, strlen(buf));
    Get_Pot->Wait();
    if (Available_Pots > 0) {
        sprintf(buf, "%*c Baby eagle %d is eating using feeding pot %d.\n", num, space, num, Available_Pots);
        write(1, buf, strlen(buf));
        Available_Pots = Available_Pots - 1;
    }
    if (Available_Pots == 0 && ! Done) {
        Mom_Asleep->Wait();
        sprintf(buf, "%*c Baby eagle %d sees all feeding pots are empty" " and wakes up the mother.\n", num, space, num);
        write(1, buf, strlen(buf));
        sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts" " preparing food.\n", num);
        write(1, buf, strlen(buf));
        Wake_Mom->Signal();
    }
    Get_Pot->Signal();
}

void BabyEagle::finish_eating(void) {
    char space = ' ';
    sprintf(buf, "%*c Baby eagle %d finishes eating.\n", num, space, num);
    write(1, buf, strlen(buf));
    Pot_Empty->Signal();
    if (Done >= 1) {
        if (Available_Pots == 0) {
            Timeout->Wait();
            Queue->Signal();
            Exit();
        }
    }
}

void BabyEagle::ThreadFunc() {
    char space = ' ';
    int r;
    sprintf(buf, "%*c Baby eagle %d started.\n", num, space, num);
    write(1, buf, strlen(buf));
    if (num == 1) {
        sprintf(buf, "%*c Baby eagle %d sees all feeding pots are empty" " and wakes up the mother.\n", num, space, num);
        write(1, buf, strlen(buf));
        sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts" " preparing food.\n", num);
        write(1, buf, strlen(buf));
        Wake_Mom->Signal();
    } while (1) {
        srand(time(NULL));
        r = rand() % 10;
        for (k = 0; k < r; k ++) Delay();
        ready_to_eat();
        srand(time(NULL));
        r = rand() % 10;
        for (k = 0; k < r; k ++) Delay();
        finish_eating();
    }
}
