#include <iostream>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "thread.h"
char mother_done;
void MotherEagleThread::goto_sleep(void) {
    char buffer[100];
    sprintf(buffer, "Mother eagle takes a nap.\n");
    write(1, buffer, strlen(buffer));
    Wakeup->Wait();
    for (int i = 1; i <= feed_pot_count; i ++) {
        Eat->Wait();
    }
}

void MotherEagleThread::food_ready(void) {
    pot_count = feed_pot_count;
    for (int i = 1; i <= feed_pot_count; i ++) {
        Hungry->Signal();
    }
}

void BabyEagleThread::ready_to_eat(void) {
    char buffer[100];
    Hungry->Wait();
    Pot->Wait();
    if (mother_done) {
        if (pot_count > 0) {
            sprintf(buffer, "%*c Baby eagle %d is eating using feeding pot %d.\n", baby_count - 1, ' ', baby_count, pot_count);
            write(1, buffer, strlen(buffer));
            sprintf(buffer, "%*c Baby eagle %d finishes eating.\n", baby_count - 1, ' ', baby_count);
            write(1, buffer, strlen(buffer));
            pot_count --;
            Pot->Signal();
            Hungry->Signal();
            Exit();
        } else {
            Pot->Signal();
            Hungry->Signal();
            Exit();
        }
    } else {
        sprintf(buffer, "%*c Baby eagle %d is eating using feeding pot %d.\n", baby_count - 1, ' ', baby_count, pot_count);
        write(1, buffer, strlen(buffer));
        if (mother_done) {
            sprintf(buffer, "%*c Baby eagle %d finishes eating.\n", baby_count - 1, ' ', baby_count);
            write(1, buffer, strlen(buffer));
            Pot->Signal();
            Exit();
        }
        pot_count --;
        if (pot_count == 0 && ! mother_done) {
            sprintf(buffer, "%*c Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", baby_count - 1, ' ', baby_count);
            write(1, buffer, strlen(buffer));
            sprintf(buffer, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", baby_count);
            write(1, buffer, strlen(buffer));
            Wakeup->Signal();
        }
        Pot->Signal();
    }
}

void BabyEagleThread::finish_eating(void) {
    Eat->Signal();
}

MotherEagleThread::MotherEagleThread(int feed_count):feed(feed_count) {
}

BabyEagleThread::BabyEagleThread(int baby_eagle_count):baby_count(baby_eagle_count) {
}

void MotherEagleThread::ThreadFunc() {
    char buffer[100];
    Thread::ThreadFunc();
    sprintf(buffer, "Mother eagle started.\n");
    write(1, buffer, strlen(buffer));
    for (int i = 0; i < feed; i ++) {
        goto_sleep();
        srand(time(NULL));
        int prep_time = rand() % 10;
        for (int j = 0; j < prep_time; j ++) {
            Delay();
        }
        sprintf(buffer, "Mother eagle says \"Feeding (%d)\"\n", i + 1);
        write(1, buffer, strlen(buffer));
        food_ready();
        srand(time(NULL));
        prep_time = rand() % 10;
        for (int j = 0; j < prep_time; j ++) {
            Delay();
        }
    }
    sprintf(buffer, "Mother eagle retires after serving %d feedings. Game is over!!!\n", feed);
    write(1, buffer, strlen(buffer));
    mother_done = 1;
}

void BabyEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    char buffer[100];
    sprintf(buffer, "%*c Baby eagle %d started.\n", baby_count - 1, ' ', baby_count);
    write(1, buffer, strlen(buffer));
    int prep_time;
    while (true) {
        srand(time(NULL));
        int prep_time = rand() % 10;
        for (int i = 0; i < prep_time; i ++) {
            Delay();
        }
        sprintf(buffer, "%*c Baby eagle %d ready to eat!\n", baby_count - 1, ' ', baby_count);
        write(1, buffer, strlen(buffer));
        ready_to_eat();
        srand(time(NULL));
        prep_time = rand() % 10;
        for (int i = 0; i < prep_time; i ++) {
            Delay();
        }
        finish_eating();
        sprintf(buffer, "%*c Baby eagle %d finishes eating.\n", baby_count - 1, ' ', baby_count);
        write(1, buffer, strlen(buffer));
    }
}
