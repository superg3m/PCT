#include "thread.h"
Semaphore foodDone("Fed Done Sem", 0);
Semaphore reFeed("Fed Done Sem", 1);
Semaphore sleepmax("sleepmax Sem", 1);
Semaphore sleepmin("sleepmin Sem", 0);
Semaphore wakeUp("Wake up Sem", 0);
Semaphore foodAvailable("Fed Done Sem", 0);
Semaphore Mutex("Mutex", 1);
int openBins = 0;
int t2 = 0;
int feedingss = 0;
int waker = 0;
mother::mother(int m, int t) {
    bins = m;
    feedings = t;
}

void mother::goto_sleep(void) {
    sleepmax.Wait();
    char buf[100];
    sprintf(buf, "Mother eagle takes a nap\n");
    write(1, buf, strlen(buf));
    sleepmin.Signal();
    wakeUp.Wait();
    sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", waker);
    write(1, buf, strlen(buf));
}

void mother::food_ready(int bins, int t) {
    t2 ++;
    char buf[100];
    sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", t2);
    write(1, buf, strlen(buf));
    reFeed.Wait();
    for (int i = 0; i < bins; i ++) {
        foodAvailable.Signal();
    }
    openBins = bins;
    foodDone.Signal();
}

void baby::ready_to_eat(void) {
    char buf[100];
    sprintf(buf, "%*sBaby eagle %d is ready to eat\n", name, "", name);
    write(1, buf, strlen(buf));
    Mutex.Wait();
    if (openBins == 0) {
        if (t2 == feedingss) {
            Mutex.Signal();
            Exit();
        }
        sleepmin.Wait();
        sprintf(buf, "%*sBaby eagle %d sees all feeding pots are empty and wakes up the " "mother.\n", name, "", name);
        write(1, buf, strlen(buf));
        waker = name;
        wakeUp.Signal();
        foodDone.Wait();
        sleepmax.Signal();
    }
    sprintf(buf, "%*sBaby eagle %d is eating using feeding pot %d.\n", name, "", name, openBins);
    write(1, buf, strlen(buf));
    if (t2 == feedingss) {
        char buf[100];
        sprintf(buf, "%*sBaby eagle %d finishes eating.\n", name, "", name);
        write(1, buf, strlen(buf));
        openBins --;
        Mutex.Signal();
        Exit();
    }
    openBins --;
    Mutex.Signal();
    foodAvailable.Wait();
}

void baby::finish_eating(void) {
    char buf[100];
    sprintf(buf, "%*sBaby eagle %d finishes eating.\n", name, "", name);
    write(1, buf, strlen(buf));
    reFeed.Signal();
}

void mother::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[100];
    feedingss = feedings;
    sprintf(buf, "Mother eagle started\n");
    write(1, buf, strlen(buf));
    while (feedings != 0) {
        srand(time(NULL));
        int m = rand() % 10;
        for (int i = 0; i < m; i ++) {
            Delay();
        }
        goto_sleep();
        food_ready(bins, feedings);
        feedings --;
        srand(time(NULL));
        m = rand() % 10;
        for (int i = 0; i < m; i ++) {
            Delay();
        }
    }
    Exit();
}

baby::baby(int i) {
    name = i;
}

void baby::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[100];
    sprintf(buf, "%*sBaby eagle %d started\n", name, "", name);
    write(1, buf, strlen(buf));
    while (1) {
        srand(time(NULL));
        int m = rand() % 10;
        for (int i = 0; i < m; i ++) {
            Delay();
        }
        ready_to_eat();
        finish_eating();
        srand(time(NULL));
        m = rand() % 10;
        for (int i = 0; i < m; i ++) {
            Delay();
        }
    }
    Exit();
}
