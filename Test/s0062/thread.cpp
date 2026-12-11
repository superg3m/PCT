#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include "thread.h"
extern int empty_pots;
extern Semaphore * ep_lock;
extern Semaphore * fp;
extern Semaphore * feed;
extern Semaphore * food_ready_sem;
extern Semaphore * retire;
extern Semaphore * end_sem;
extern Semaphore * request;
int req;
int done = 0;
void goto_sleep();
void food_ready();
void end();
void ready_to_eat();
void finish_eating();
MotherEagle::MotherEagle(int feedings, int m, int n) {
    total_feedings = feedings;
    total_pots = m;
    baby_eagles = n;
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char * msg = "Mother eagle started.\n";
    write(1, msg, strlen(msg));
    while (cur_total_feedings < total_feedings) {
        goto_sleep();
        Delay();
        food_ready();
        while (empty_pots < total_pots) write(1, "", 0);
        Delay();
    }
    done = 1;
    while (empty_pots < total_pots);
    for (int i = 0; i < baby_eagles; i ++) retire->Wait();
    end();
    end_sem->Signal();
}

void MotherEagle::goto_sleep() {
    char * msg = "Mother eagle takes a nap.\n";
    write(1, msg, strlen(msg));
    feed->Wait();
}

void MotherEagle::food_ready() {
    char buf[256];
    sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", req);
    write(1, buf, strlen(buf));
    ep_lock->Wait();
    empty_pots = 0;
    ep_lock->Signal();
    for (int i = 0; i < total_pots; i ++) {
        food_ready_sem->Signal();
        fp->Signal();
    }
    char buf2[256];
    sprintf(buf2, "Mother eagle says \"Feeding (%d)\"\n", req);
    write(1, buf2, strlen(buf2));
    cur_total_feedings ++;
    return;
}

void MotherEagle::end() {
    char buf[256];
    sprintf(buf, "Mother eagle retires after serving %d feedings. Game is over!!!\n", cur_total_feedings);
    write(1, buf, strlen(buf));
    return;
}

BabyEagle::BabyEagle(int num, int m) {
    id = num;
    total_pots = m;
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[256];
    int length = 0;
    for (int i = 0; i < id; i ++) length += sprintf(& buf[length], " ");
    length += sprintf(& buf[length], "Baby eagle %d started.\n", id);
    write(1, buf, strlen(buf));
    while (1) {
        Delay();
        ready_to_eat();
        Delay();
        finish_eating();
    }
}

void BabyEagle::ready_to_eat() {
    if (done) Exit();
    char buf[256];
    int length = 0;
    for (int i = 0; i < id; i ++) length += sprintf(& buf[length], " ");
    length += sprintf(& buf[length], "Baby eagle %d is ready to eat!\n", id);
    write(1, buf, strlen(buf));
    ep_lock->Wait();
    if (empty_pots == total_pots) {
        request->Wait();
        req = id;
        if (done) Exit();
        char buf[256];
        int length = 0;
        for (int i = 0; i < id; i ++) length += sprintf(& buf[length], " ");
        length += sprintf(& buf[length], "Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", id);
        write(1, buf, strlen(buf));
        feed->Signal();
    }
    ep_lock->Signal();
    request->Signal();
    food_ready_sem->Wait();
    fp->Wait();
    ep_lock->Wait();
    cur_pot = empty_pots;
    empty_pots ++;
    ep_lock->Signal();
    retire->Wait();
    char buf2[256];
    int length2 = 0;
    for (int i = 0; i < id; i ++) length2 += sprintf(& buf2[length2], " ");
    length2 += sprintf(& buf2[length2], "Baby eagle %d is eating using feeding pot %d.\n", id, cur_pot + 1);
    write(1, buf2, strlen(buf2));
}

void BabyEagle::finish_eating() {
    char buf[256];
    int length = 0;
    for (int i = 0; i < id; i ++) length += sprintf(& buf[length], " ");
    length += sprintf(& buf[length], "Baby eagle %d finishes eating.\n", id);
    write(1, buf, strlen(buf));
    retire->Signal();
}
