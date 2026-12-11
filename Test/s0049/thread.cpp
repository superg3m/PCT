#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "thread.h"
#include "agent.h"
#include <cstdlib>
#include <stdlib.h>
#include <unistd.h>
void safe_write(const char * msg) {
    write(STDOUT_FILENO, msg, strlen(msg));
}

Eagle::Eagle(int id_, Mother * mother_) {
    id = id_;
    mother = mother_;
}

void Eagle::ThreadFunc() {
    Thread::ThreadFunc();
    char buff[100];
    sprintf(buff, "%*sBaby eagle %d started.\n", id, "", id);
    safe_write(buff);
    while (1) {
        Delay();
        Delay();
        ready_to_eat();
        Delay();
        finish_eating();
        if (mother->finished) Exit();
    }
}

void Eagle::ready_to_eat() {
    mother->feeding_pots_mutex->Lock();
    bool found_food = false;
    char buff[100];
    while (! found_food) {
        for (int i = 0; i < mother->m; i ++) {
            if (mother->pots[i].state == State::Full) {
                mother->pots[i].state = State::InUse;
                pot_eating = i;
                found_food = true;
                mother->feeding_pots_mutex->Unlock();
                return;
            }
        }
        bool all_empty = true;
        for (int i = 0; i < mother->m; i ++) {
            if (mother->pots[i].state != State::Empty) {
                all_empty = false;
                break;
            }
        }
        if (all_empty && ! mother->mother_awake) {
            mother->pot_count_mutex->Lock();
            if (! mother->mother_awake) {
                mother->mother_awake = true;
                mother->pot_count_mutex->Unlock();
                mother->feeding_pots_mutex->Unlock();
                mother->wake_up->Signal();
                mother->food_available->Wait();
                mother->feeding_pots_mutex->Lock();
                continue;
            }
            mother->pot_count_mutex->Unlock();
        }
        mother->feeding_pots_mutex->Unlock();
        mother->food_available->Wait();
        mother->feeding_pots_mutex->Lock();
    }
}

void Eagle::finish_eating() {
    mother->feeding_pots_mutex->Lock();
    char buff[100];
    sprintf(buff, "%*sBaby eagle %d finishes eating pot %d\n", id, "", id, pot_eating);
    safe_write(buff);
    mother->pots[pot_eating].state = State::Empty;
    mother->feeding_pots_mutex->Unlock();
}

Mother::Mother(int m_, int n_, int t_) {
    m = m_;
    n = n_;
    t = t_;
    feedings_done = 1;
    finished = false;
    wake_up = new Semaphore("wake up", 0);
    eating_done = new Semaphore("done eating", 0);
    feeding_pots_mutex = new Mutex("feeding pots Mutex");
    pot_count_mutex = new Mutex("pot counting Mutex");
    food_available = new Semaphore("food available", 0);
    terminated = new Semaphore("terminate the entire program", 0);
    all_done = new Semaphore("all eagles are done", 0);
    feeding_pots_mutex->Lock();
    pots =(Pot *) malloc(sizeof(Pot) * m);
    for (int i = 0; i < m; i ++) {
        pots[i].state = State::Empty;
        pots[i].pot = new Mutex("pot");
    }
    empty_pots = 0;
    feeding_pots_mutex->Unlock();
    done = new Semaphore("Done", 0);
}

void Mother::ThreadFunc() {
    Thread::ThreadFunc();
    char buff[100];
    safe_write("Mother eagle started.\n");
    for (int i = 0; i < t; i ++) {
        goto_sleep();
        Delay();
        food_ready();
        Delay();
        Delay();
        feedings_done ++;
    }
    finished = true;
    all_done->Wait();
    sprintf(buff, "Mother eagle retires after serving %d feedings. Game is over!!!\n", t);
    safe_write(buff);
    terminated->Signal();
    Exit();
}

void Mother::goto_sleep() {
    safe_write("Mother eagle takes a nap.\n");
    mother_awake = false;
    wake_up->Wait();
}

void Mother::food_ready() {
    feeding_pots_mutex->Lock();
    char buff[100];
    sprintf(buff, "Mother eagle woken up");
    safe_write(buff);
    empty_pots = 0;
    for (int i = 0; i < m; i ++) {
        pots[i].state = State::Full;
        pots[i].counted = false;
    }
    food_available->Signal();
    sprintf(buff, "Mother eagle says \"Feeding (%d)\"\n", feedings_done);
    safe_write(buff);
    feeding_pots_mutex->Unlock();
}
