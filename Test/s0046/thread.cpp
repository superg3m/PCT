#include "thread.h"
#include <iostream>
#include <cstdlib>
#define PRINTBUFSIZE 2048
using namespace std;
int feeding_count = 0;
int filled_pots = 0;
int num_eating = 0;
int m, t;
Semaphore pots_mutex("", 1);
Semaphore eats_mutex("", 1);
Semaphore baby_ready_eat("", 1);
Semaphore baby_eat("", 1);
Semaphore mother("", 0);
Semaphore retire("", 0);
MotherEagleThread::MotherEagleThread(int m_val, int n_val, int t_val) {
    m = m_val;
    n = n_val;
    t = t_val;
    offset = 0;
}

void MotherEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    offset += snprintf(offset + buf, PRINTBUFSIZE, "Mother eagle started.\n");
    write(1, buf, offset);
    offset = 0;
    for (int i = 1; i <= t; i ++) {
        goto_sleep();
        Delay();
        food_ready(i);
    }
    retire.Wait();
    offset += snprintf(offset + buf, PRINTBUFSIZE, "Mother eagle retires after serving %d feedings. Game is over!!!\n", t);
    write(1, buf, offset);
    offset = 0;
}

void goto_sleep() {
    char buf[PRINTBUFSIZE];
    int offset = 0;
    offset += snprintf(offset + buf, PRINTBUFSIZE, "Mother eagle takes a nap\n");
    write(1, buf, offset);
    offset = 0;
    mother.Wait();
}

void food_ready(int feeding_num) {
    char buf[PRINTBUFSIZE];
    int offset = 0;
    filled_pots = m;
    feeding_count ++;
    offset += snprintf(offset + buf, PRINTBUFSIZE, "Mother eagle says \"Feeding (%d)\"\n", feeding_num);
    write(1, buf, offset);
    offset = 0;
    baby_eat.Signal();
    for (int i = 0; i < m; i ++) baby_ready_eat.Signal();
}

BabyEagleThread::BabyEagleThread(int id_val) {
    id = id_val;
    offset = 0;
}

void BabyEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    string indent = string(id, ' ');
    offset += snprintf(buf + offset, PRINTBUFSIZE, "%sBaby eagle %d started\n", indent.c_str(), id);
    write(1, buf, offset);
    offset = 0;
    while (true) {
        Delay();
        ready_to_eat(id);
        Delay();
        finish_eating(id);
    }
}

void ready_to_eat(int id) {
    char buf[PRINTBUFSIZE];
    int offset = 0;
    string indent = string(id, ' ');
    baby_ready_eat.Wait();
    offset += snprintf(buf + offset, PRINTBUFSIZE, "%sBaby eagle %d ready to eat\n", indent.c_str(), id);
    write(1, buf, offset);
    offset = 0;
    pots_mutex.Wait();
    if (filled_pots <= 0 && feeding_count < t) {
        offset += snprintf(buf + offset, PRINTBUFSIZE, "%sBaby eagle %d sees that all feeding pots are empty and wakes up the mother.\n", indent.c_str(), id);
        write(1, buf, offset);
        offset = 0;
        baby_eat.Wait();
        mother.Signal();
        offset += snprintf(buf + offset, PRINTBUFSIZE, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", id);
        write(1, buf, offset);
        offset = 0;
    }
    baby_eat.Wait();
    if (filled_pots > 0) {
        offset += snprintf(buf + offset, PRINTBUFSIZE, "%sBaby eagle %d eats pot %d\n", indent.c_str(), id, m - filled_pots + 1);
        write(1, buf, offset);
        offset = 0;
        filled_pots --;
        num_eating ++;
    }
    pots_mutex.Signal();
    baby_eat.Signal();
}

void finish_eating(int id) {
    char buf[PRINTBUFSIZE];
    int offset = 0;
    string indent = string(id, ' ');
    eats_mutex.Wait();
    num_eating --;
    offset += snprintf(buf + offset, PRINTBUFSIZE, "%sBaby eagle %d finished eating\n", indent.c_str(), id);
    write(1, buf, offset);
    offset = 0;
    if (filled_pots <= 0) {
        if (feeding_count >= t) {
            if (num_eating <= 0) {
                retire.Signal();
                Exit();
            }
        }
    }
    eats_mutex.Signal();
}
