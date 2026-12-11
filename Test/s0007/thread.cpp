#include "thread.h"
#include <ThreadClass.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
void print(char * string, int id = - 1);
int ready_to_eat(int id);
void finish_eating(int potNum, int id);
int goto_sleep();
void food_ready();
Mutex checkPots;
Semaphore pots("pots", 0);
Semaphore potsEmpty("potsEmpty", 0);
Semaphore motherAsleep("motherAsleep", 0);
Semaphore lastFeeding("lastFeeding", 0);
int wakingUpMother = 0;
int waitingEagles = 0;
void Baby::ThreadFunc() {
    Thread::ThreadFunc();
    char buffer[1024];
    sprintf(buffer, "Baby eagle %d started.", id + 1);
    print(buffer, id);
    while (1) {
        Delay();
        int potNum = ready_to_eat(id);
        Delay();
        finish_eating(potNum, id);
    }
    Exit();
}

int ready_to_eat(int id) {
    char buffer[1024];
    sprintf(buffer, "Baby eagle %d is ready to eat.", id + 1);
    while (true) {
        checkPots.Lock();
        for (int i = 0; i < m; i ++) {
            if (potArr[i] == 0) {
                potArr[i] = 1;
                print(buffer, id);
                checkPots.Unlock();
                sprintf(buffer, "Baby eagle %d is eating using feeding pot %d.", id + 1, i + 1);
                print(buffer, id);
                return i;
            }
        }
        if (wakingUpMother == 0 && timesFed < t) {
            wakingUpMother = 1;
            motherAsleep.Wait();
            sprintf(buffer, "Baby eagle %d sees all feeding pots are empty and wakes up the " "mother.", id + 1);
            print(buffer, id);
            awokenBy = id;
            waitingEagles ++;
            checkPots.Unlock();
            potsEmpty.Signal();
            pots.Wait();
            continue;
        }
        waitingEagles ++;
        checkPots.Unlock();
        pots.Wait();
    }
}

void finish_eating(int potNum, int id) {
    potArr[potNum] = 2;
    char buffer[1024];
    sprintf(buffer, "Baby eagle %d finishes eating.", id + 1);
    print(buffer, id);
    if (timesFed >= t) {
        lastFeeding.Signal();
    }
}

void Mother::ThreadFunc() {
    Thread::ThreadFunc();
    char buffer[1024];
    sprintf(buffer, "Mother eagle started.");
    print(buffer);
    while (true) {
        int endTime = goto_sleep();
        if (endTime == 1) {
            sprintf(buffer, "Mother eagle retires after serving %d feedings. Game is over!!!", t);
            print(buffer);
            Exit();
        }
        Delay();
        food_ready();
        Delay();
    }
}

int goto_sleep() {
    if (timesFed >= t) {
        motherAsleep.Signal();
        for (int i = 0; i < m; i ++) {
            lastFeeding.Wait();
        }
        return 1;
    } else {
        char buffer[1024];
        sprintf(buffer, "Mother eagle takes a nap.");
        print(buffer);
        motherAsleep.Signal();
        potsEmpty.Wait();
        sprintf(buffer, "Mother eagle is awoke by baby eagle %d and starts preparing food.", awokenBy + 1);
        print(buffer);
    }
    return 0;
}

void food_ready() {
    checkPots.Lock();
    for (int i = 0; i < m; i ++) {
        potArr[i] = 0;
    }
    for (int i = 0; i < waitingEagles; i ++) {
        pots.Signal();
    }
    waitingEagles = 0;
    timesFed ++;
    wakingUpMother = 0;
    char buffer[1024];
    sprintf(buffer, "Mother eagle says \"Feeding (%d)\"", timesFed);
    print(buffer);
    checkPots.Unlock();
}

void print(char * string, int id) {
    char buffer[1024];
    sprintf(buffer, "%*s%s\n", id + 1, "", string);
    write(1, buffer, strlen(buffer));
}
