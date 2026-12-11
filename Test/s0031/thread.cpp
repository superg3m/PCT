#include "thread.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
int m, n, t;
int pots_in_use = 0;
bool woke_mother = false;
bool mother_retired = false;
Mutex * mutex = new Mutex("Global Mutex");
Semaphore * pots_available = new Semaphore("Pots Available", 0);
Semaphore * pots_filled = new Semaphore("Pots Filled", 0);
MotherEagle::MotherEagle() : Thread("Mother Eagle") {
}

BabyEagle::BabyEagle(int eagle_id) : Thread("Baby Eagle"), id(eagle_id) {
}

void MotherEagle::ThreadFunc() {
    mutex->Lock();
    std::cout << "Mother eagle started.\n";
    mutex->Unlock();
    for (int i = 1; i <= t; ++ i) {
        goto_sleep();
        Delay();
        food_ready(i);
    }
    mutex->Lock();
    mother_retired = true;
    std::cout << "Mother eagle retires after serving " << t << " feedings. Game is over!!!\n";
    mutex->Unlock();
    for (int i = 0; i < n; ++ i) {
        pots_filled->Signal();
    }
}

void MotherEagle::goto_sleep() {
    pots_available->Wait();
}

void MotherEagle::food_ready(int feeding_number) {
    mutex->Lock();
    pots_in_use = m;
    std::cout << "Mother eagle says \"Feeding (" << feeding_number << ")\"\n";
    woke_mother = false;
    mutex->Unlock();
    for (int i = 0; i < m; ++ i) {
        pots_filled->Signal();
    }
}

void BabyEagle::ThreadFunc() {
    mutex->Lock();
    std::cout << std::string(id, ' ') << "Baby eagle " << id << " started.\n";
    mutex->Unlock();
    while (true) {
        Delay();
        mutex->Lock();
        if (mother_retired) {
            mutex->Unlock();
            break;
        }
        mutex->Unlock();
        ready_to_eat();
        mutex->Lock();
        if (mother_retired) {
            mutex->Unlock();
            break;
        }
        mutex->Unlock();
        Delay();
        finish_eating();
    }
}

void BabyEagle::ready_to_eat() {
    mutex->Lock();
    if (mother_retired) {
        mutex->Unlock();
        return;
    }
    std::cout << std::string(id, ' ') << "Baby eagle " << id << " is ready to eat!\n";
    if (pots_in_use == 0) {
        if (! woke_mother) {
            woke_mother = true;
            std::cout << std::string(id, ' ') << "Baby eagle " << id << " sees all feeding pots are empty and wakes up the mother.\n";
            pots_available->Signal();
        }
        mutex->Unlock();
        pots_filled->Wait();
        mutex->Lock();
        if (mother_retired) {
            mutex->Unlock();
            return;
        }
        mutex->Unlock();
    } else {
        pots_in_use --;
        std::cout << std::string(id, ' ') << "Baby eagle " << id << " is eating using a feeding pot.\n";
        mutex->Unlock();
    }
}

void BabyEagle::finish_eating() {
    mutex->Lock();
    if (mother_retired) {
        mutex->Unlock();
        return;
    }
    std::cout << std::string(id, ' ') << "Baby eagle " << id << " finishes eating.\n";
    mutex->Unlock();
}
