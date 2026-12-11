#include "thread.h"
Semaphore sleeping {
    "sleeping", 0
};
Semaphore Bowls {
    "bowls", 0
};
Semaphore FoodReady {
    "Food", 0
};
Semaphore RetireTimer {
    "RT", 0
};
Mutex RequestToEat {
    "RQE"
};
Mutex Queue {
    "Queue"
};
Mutex Retirement {
    "Retire"
};
int eaters = 0, foodLeft = 0, caller;
#pragma region "Baby"
BabyEagle::BabyEagle(int i) :id(i) {
    ThreadName.seekp(0, ios::beg);
}

void BabyEagle::ThreadFunc() {
    writef("%sBaby eagle %d started.\n", string(id, ' ').c_str(), id);
    while (1) {
        int time =(rand() /(RAND_MAX /(100000)));
        Delay(time);
        ready_to_eat();
        Delay(time);
        finish_eating();
    }
}

int BabyEagle::ready_to_eat() {
    Bowls.Wait();
    RequestToEat.Lock();
    writef("%sBaby eagle %d ready to eat.\n", std::string(id, ' ').c_str(), id, eaters);
    while (foodLeft <= 0) {
        if (! Queue.IsLocked()) {
            Queue.Lock();
            writef("%sBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", string(id, ' ').c_str(), id);
            caller = id;
            RequestToEat.Unlock();
            while (eaters);
            sleeping.Signal();
            FoodReady.Wait();
        } else {
            RequestToEat.Unlock();
            FoodReady.Wait();
        }
        RequestToEat.Lock();
    }
    Queue.Unlock();
    foodLeft --;
    eaters ++;
    writef("%sBaby eagle %d is eating using feeding pot %d\n", string(id, ' ').c_str(), id, foodLeft + 1);
    RequestToEat.Unlock();
    return 0;
}

void BabyEagle::finish_eating() {
    Bowls.Signal();
    RequestToEat.Lock();
    eaters --;
    RequestToEat.Unlock();
    writef("%sBaby eagle %d finishes eating.\n", string(id, ' ').c_str(), id);
}

#pragma endregion
#pragma region "Mother"
MomEagle::MomEagle(int m, int t, int n) :m(m), t(t), n(n) {
    ThreadName.seekp(0, ios::beg);
}

void MomEagle::ThreadFunc() {
    for (int i = 0; i < m; i ++) {
        Bowls.Signal();
    }
    for (int i = 0; i < t; i ++) {
        goto_sleep();
        writef("Mother eagle is awoke by baby eagle %d and starts preparing food.\n", caller);
        int delay = rand();
        int time =(rand() /(RAND_MAX /(100000)));
        Delay(time);
        food_ready(m);
    }
    goto_sleep();
    RequestToEat.Lock();
    writef("Mother eagle retires after serving %d feedings. Game ends!!!\n", t);
}

void MomEagle::goto_sleep() {
    writef("Mother eagle takes a nap.\n");
    sleeping.Wait();
    return;
}

void MomEagle::food_ready(int m) {
    RequestToEat.Lock();
    for (int i = 0; i < m; i ++) {
        writef("Mother eagle says \"Feeding (%d)\"\n", i);
        FoodReady.Signal();
        foodLeft ++;
    }
    FoodReady.Signal();
    RequestToEat.Unlock();
}

#pragma endregion
#pragma region "helpers"
int writef(const char * string,...) {
    va_list pointer;
    va_start(pointer, string);
    char * buf =(char *) malloc(sizeof(char) * 1024);
    write(1, buf, vsprintf(buf, string, pointer));
    va_end(pointer);
    return 0;
}

#pragma endregion
