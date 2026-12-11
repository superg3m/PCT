#include "thread.h"
#include <string.h>
int feedingPots;
bool over;
Semaphore * Pots;
Semaphore * PotLock;
Semaphore * Wake;
Semaphore * WakeLock;
void BabyPrint(int i) {
    char buf[128];
    for (int x = 0; x < i; x ++) {
        buf[x] = ' ';
    }
    buf[i] = '\0';
    write(1, buf, strlen(buf));
}

BabyEagleThread::BabyEagleThread(int i) : i(i) {
    ThreadName.seekp(0, ios::beg);
}

MotherEagleThread::MotherEagleThread(int m, int t) : m(m), t(t) {
    ThreadName.seekp(0, ios::beg);
}

void BabyEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[128];
    BabyPrint(i);
    sprintf(buf, "Baby eagle %d started\n", i);
    write(1, buf, strlen(buf));
    while (1) {
        Delay();
        BabyPrint(i);
        sprintf(buf, "Baby eagle %d is ready to eat\n", i);
        write(1, buf, strlen(buf));
        ready_to_eat();
        Delay();
        finish_eating(i);
        Delay();
        if (over && feedingPots == 0) {
            break;
        }
    }
    Exit();
}

void BabyEagleThread::ready_to_eat() {
    char buf[128];
    PotLock->Wait();
    if (feedingPots != 0) {
        feedingPots --;
        BabyPrint(i);
        sprintf(buf, "Baby eagle %d is eating using feeding pot %d\n", i, feedingPots + 1);
        write(1, buf, strlen(buf));
    } else {
        if (! over) {
            WakeLock->Wait();
            BabyPrint(i);
            sprintf(buf, "Baby eagle %d sees all feeding pots are empty and wakes up the mother\n", i);
            write(1, buf, strlen(buf));
            Wake->Signal();
        }
    }
    PotLock->Signal();
}

void BabyEagleThread::finish_eating(int i) {
    char buf[128];
    BabyPrint(i);
    sprintf(buf, "Baby eagle %d finishes eating\n", i);
    write(1, buf, strlen(buf));
}

void MotherEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[128];
    sprintf(buf, "Mother eagle started\n");
    write(1, buf, strlen(buf));
    int temp = t;
    for (int i = 1; i <= t; i ++) {
        goto_sleep();
        Delay();
        food_ready(m, i);
        Delay();
    }
    over = true;
    sprintf(buf, "Mother eagle retires after serving %d feedings. Game is over!!!\n", temp);
    write(1, buf, strlen(buf));
    Exit();
}

void MotherEagleThread::goto_sleep() {
    char buf[128];
    Wake->Wait();
    sprintf(buf, "Mother eagle takes a nap\n");
    write(1, buf, strlen(buf));
}

void MotherEagleThread::food_ready(int m, int t) {
    char buf[128];
    sprintf(buf, "Mother eagle is awoke by baby eagle and starts preparing food\n");
    write(1, buf, strlen(buf));
    feedingPots = m;
    WakeLock->Signal();
    sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", t);
    write(1, buf, strlen(buf));
}
