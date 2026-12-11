#include "thread.h"
#include <stdarg.h>
#include <string.h>
#include <ThreadClass.h>
#define BUFF_SIZE 1024
Mutex mtx_signal_count();
Mutex pot_acess("pot_access");
Semaphore sem_mother_sleeping("sleep", 0);
Semaphore sem_baby_eagle("baby_eagles", 0);
Semaphore sem_mother_retired("mother retired", 0);
extern int m, n, t;
extern int * pots;
int signal_sent = 0;
int mother_awake = 0;
int target_baby;
int feeding_tracker = 0;
int mother_retired = 0;
int pots_filled = 0;
void customPrint(int n, const char * print_format, ...) {
    char buffer[BUFF_SIZE];
    va_list args;
    va_start(args, print_format);
    std::string spaces(n, ' ');
    int adjusted_format = vsnprintf(buffer, BUFF_SIZE - n, print_format, args);
    va_end(args);
    std::string print_output = spaces + std::string(buffer, adjusted_format);
    write(STDOUT_FILENO, print_output.c_str(), print_output.size());
}

MotherEagle::MotherEagle(int pots, int feedings) : total_feedings(feedings), total_pots(pots) {
    customPrint(0, "Mother Eagle Created!\n");
}

void MotherEagle::food_ready() {
    pot_access.Lock();
    customPrint(0, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", target_baby);
    for (int i = 0; i < total_pots; i ++) {
        pots[i] = 1;
    }
    pots_filled = total_pots;
    total_feedings --;
    feeding_tracker ++;
    customPrint(0, "Mother eagle says \"Feeding (%d)\"\n", feeding_tracker);
    mother_awake = 0;
    for (int i = 0; i < n; i ++) {
        sem_baby_eagle.Signal();
    }
    pot_access.Unlock();
}

void MotherEagle::goto_sleep() {
    customPrint(0, "Mother eagle takes a nap.\n");
    sem_mother_sleeping.Wait();
}

void MotherEagle::retire() {
    mother_retired = 1;
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    customPrint(0, "Mother eagle started.\n");
    int delay;
    while (total_feedings > 0) {
        goto_sleep();
        delay =(int)(drand48() * 100);
        for (int i = 0; i < delay; i ++) {
            Delay();
        }
        food_ready();
    }
    retire();
    Exit();
}

BabyEagle::BabyEagle(int uid, MotherEagle * mother, int index) : baby_eagle_uid(uid), motherReference(mother), eat_index(index) {
}

void BabyEagle::ready_to_eat() {
    if (mother_awake) {
        sem_baby_eagle.Wait();
    }
    motherReference->pot_access.Lock();
    customPrint(baby_eagle_uid, "Baby eagle %d is ready to eat!\n", baby_eagle_uid);
    signal_sent = 1;
    eat_index = - 5;
    for (int i = 0; i < m; i ++) {
        if (pots[i] != 0) {
            signal_sent = 0;
        }
        if (pots[i] == 1) {
            eat_index = i;
            break;
        }
    }
    if (signal_sent && ! mother_awake && ! mother_retired) {
        customPrint(baby_eagle_uid, "Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", baby_eagle_uid);
        target_baby = baby_eagle_uid;
        mother_awake = 1;
        sem_mother_sleeping.Signal();
    } else if (pots[eat_index] == 1) {
        pots[eat_index] = - 1;
        customPrint(baby_eagle_uid, "Baby eagle %d is eating using feeding pot %d\n", baby_eagle_uid, eat_index + 1);
    }
    motherReference->pot_access.Unlock();
}

void BabyEagle::finished_eating() {
    motherReference->pot_access.Lock();
    if (eat_index != - 5) {
        pots[eat_index] = 0;
        pots_filled --;
    }
    customPrint(baby_eagle_uid, "Baby eagle %d finishes eating.\n", baby_eagle_uid);
    motherReference->pot_access.Unlock();
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    int delay;
    customPrint(baby_eagle_uid, "Baby eagle %d started.\n", baby_eagle_uid);
    while (1) {
        delay =(int)(drand48() * 100);
        for (int i = 0; i < delay; i ++) {
            Delay();
        }
        ready_to_eat();
        delay =(int)(drand48() * 100);
        for (int i = 0; i < delay; i ++) {
            Delay();
        }
        finished_eating();
        if (mother_retired && pots_filled == 0) {
            break;
        }
    }
    Exit();
}
