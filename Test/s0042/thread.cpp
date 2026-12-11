#include "thread.h"
#include <iostream>
using namespace std;
extern Semaphore * pots_sem;
extern Semaphore * mother_sleep_sem;
extern Mutex * wake_mutex;
extern Mutex * pots_mutex;
extern int available_pots;
extern int feedings_count;
int random_number(int min, int max) {
    return rand() %(max - min + 1) + min;
}

char * get_spaces(int id) {
    char * spaces = new char[id * 2 + 1];
    for (int i = 0; i < id * 2; i ++) {
        spaces[i] = ' ';
    }
    spaces[id * 2] = '\0';
    return spaces;
}

MotherEagle::MotherEagle(int t, int m) {
    cout << "Mother Eagle started.\n";
    total_feedings = t;
    pot_count = m;
    available_pots = 0;
    feedings_count = 0;
    done = false;
}

BabyEagle::BabyEagle(int id, int t, MotherEagle * mom) {
    char buffer[100];
    snprintf(buffer, sizeof(buffer), "%sBaby Eagle %d started\n", get_spaces(id), id);
    cout << buffer;
    eagle_id = id;
    total_feedings = t;
    mother = mom;
}

void MotherEagle::ThreadFunc() {
    while (true) {
        pots_mutex->Lock();
        if (feedings_count >= total_feedings) {
            pots_mutex->Unlock();
            break;
        }
        pots_mutex->Unlock();
        goto_sleep(feedings_count);
        Delay(random_number(1, 10));
        food_ready();
        Delay(random_number(1, 10));
    }
    pots_mutex->Lock();
    done = true;
    pots_mutex->Unlock();
    Exit();
}

void MotherEagle::goto_sleep(int eagle_num) {
    cout << "Mother eagle takes a nap.\n";
    mother_sleep_sem->Wait();
    cout << "Mother eagle is woken up by baby eagle and starts preparing food.\n";
}

void MotherEagle::food_ready() {
    pots_mutex->Lock();
    available_pots = pot_count;
    feedings_count ++;
    char buffer[100];
    snprintf(buffer, sizeof(buffer), "Mother eagle says \"Feeding (%d)\".\n", feedings_count);
    cout << buffer;
    for (int i = 0; i < pot_count; i ++) {
        pots_sem->Signal();
    }
    pots_mutex->Unlock();
}

void BabyEagle::ThreadFunc() {
    while (true) {
        pots_mutex->Lock();
        if (mother->done || feedings_count > total_feedings) {
            pots_mutex->Unlock();
            break;
        }
        pots_mutex->Unlock();
        Delay(random_number(1, 10));
        ready_to_eat();
        Delay(random_number(1, 10));
        finish_eating();
    }
    Exit();
}

void BabyEagle::ready_to_eat() {
    char buffer[100];
    snprintf(buffer, sizeof(buffer), "%sBaby Eagle %d is ready to eat.\n", get_spaces(eagle_id), eagle_id);
    cout << buffer;
    pots_mutex->Lock();
    if (available_pots == 0) {
        snprintf(buffer, sizeof(buffer), "%sBaby Eagle %d sees all pots are empty.\n", get_spaces(eagle_id), eagle_id);
        cout << buffer;
        pots_mutex->Unlock();
        wake_mutex->Lock();
        pots_mutex->Lock();
        if (available_pots == 0) {
            snprintf(buffer, sizeof(buffer), "%sBaby Eagle %d sees all feeding pots are empty and wakes up the mother.\n", get_spaces(eagle_id), eagle_id);
            cout << buffer;
            mother_sleep_sem->Signal();
        }
        wake_mutex->Unlock();
    }
    pots_mutex->Unlock();
    if (feedings_count >= total_feedings) return;
    pots_sem->Wait();
    pots_mutex->Lock();
    available_pots --;
    snprintf(buffer, sizeof(buffer), "%sBaby Eagle %d is eating using pot %d\n", get_spaces(eagle_id), eagle_id, available_pots + 1);
    cout << buffer;
    pots_mutex->Unlock();
}

void BabyEagle::finish_eating() {
    char buffer[100];
    snprintf(buffer, sizeof(buffer), "%sBaby Eagle %d finishes eating.\n", get_spaces(eagle_id), eagle_id);
    cout << buffer;
    if (feedings_count >= total_feedings) return;
}
