#include <iostream>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "thread.h"
MotherEagle::MotherEagle(int t) :feedings(t) {
}

BabyEagle::BabyEagle(int n) :id(n) {
}

void MotherEagle::goto_sleep() {
    char buffer[1024];
    sprintf(buffer, "Mother eagle takes a nap.\n");
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    Wake->Wait();
}

void MotherEagle::food_ready() {
    food = m;
    for (int i = 1; i <= m; i ++) {
        Queue->Signal();
    }
    Ready->Signal();
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buffer[1024];
    sprintf(buffer, "Mother eagle started\n");
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    for (int i = 0; i < feedings; i ++) {
        goto_sleep();
        sprintf(buffer, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", b);
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
        srand(time(NULL));
        int random = rand() % 256;
        for (int j = 0; j < random; j ++) {
            Delay();
        }
        sprintf(buffer, "Mother eagle says \"Feeding (%d)\"\n", i + 1);
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
        food_ready();
        srand(time(NULL));
        random = rand() % 256;
        for (int j = 0; j < random; j ++) {
            Delay();
        }
    }
    retire = true;
    Race->Signal();
    Ready->Signal();
    Exit();
}

void BabyEagle::ready_to_eat() {
    char buffer[1024];
    Race->Wait();
    if (retire) {
        Race->Signal();
        Exit();
    }
    if (food <= 0) {
        sprintf(buffer, "%*c Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", id - 1, ' ', id);
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
        Wake->Signal();
        b = id;
        Ready->Wait();
        if (retire) {
            Race->Signal();
            Exit();
        }
    }
    Queue->Wait();
    Race->Signal();
    sprintf(buffer, "%*c Baby eagle %d is eating using feeding pot %d.\n", id - 1, ' ', id, food);
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    food = food - 1;
}

void BabyEagle::finish_eating() {
    char buffer[1024];
    sprintf(buffer, "%*cBaby eagle %d finishes eating.\n",(id), ' ', id);
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    Queue->Signal();
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buffer[1024];
    while (1) {
        srand(time(NULL));
        int random = rand() % 256;
        for (int j = 0; j < random; j ++) {
            Delay();
        }
        sprintf(buffer, "%*cBaby eagle %d is ready to eat.\n",(id), ' ', id);
        write(1, buffer, strlen(buffer));
        memset(buffer, 0, sizeof(buffer));
        ready_to_eat();
        srand(time(NULL));
        random = rand() % 256;
        for (int j = 0; j < random; j ++) {
            Delay();
        }
        finish_eating();
    }
}
