#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include "thread.h"
Semaphore feeding_pots_empty("FeedingPotsEmpty", 0);
Semaphore mother_asleep("MotherAsleep", 0);
Semaphore mutex_lock("Mutex", 1);
int available_pots = 0;
int feedings_remaining = 0;
int last_waker_id = - 1;
bool mother_awake = false;
MotherEagle::MotherEagle(int total_feedings) : total_feedings(total_feedings) {
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    {
        mutex_lock.Wait();
        std::cout << "Mother eagle started.\n";
        mutex_lock.Signal();
    } while (feedings_remaining > 0) {
        goto_sleep();
        Delay();
        food_ready();
        Delay();
    }
    Exit();
}

void MotherEagle::goto_sleep() {
    mutex_lock.Wait();
    std::cout << "Mother eagle takes a nap.\n";
    mutex_lock.Signal();
    mother_asleep.Wait();
}

void MotherEagle::food_ready() {
    mutex_lock.Wait();
    std::cout << "Mother eagle is awoke by baby eagle " << last_waker_id << " and starts preparing food.\n";
    available_pots = feedings_remaining > 0 ? available_pots : 0;
    std::cout << "Mother eagle says \"Feeding (" << total_feedings - feedings_remaining + 1 << ")\"\n";
    feedings_remaining --;
    mother_awake = false;
    mutex_lock.Signal();
    feeding_pots_empty.Signal();
}

BabyEagle::BabyEagle(int id) : id(id) {
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    mutex_lock.Wait();
    std::cout << std::string(id, ' ') << "Baby eagle " << id << " started.\n";
    mutex_lock.Signal();
    while (feedings_remaining > 0 || available_pots > 0) {
        ready_to_eat();
        Delay();
        finish_eating();
    }
    Exit();
}

void BabyEagle::ready_to_eat() {
    mutex_lock.Wait();
    if (available_pots == 0 && feedings_remaining > 0 && ! mother_awake) {
        last_waker_id = id;
        mother_awake = true;
        std::cout << std::string(id, ' ') << "Baby eagle " << id << " sees all feeding pots are empty and wakes up the mother.\n";
        mother_asleep.Signal();
    } else if (available_pots > 0) {
        int pot_number = available_pots;
        available_pots --;
        std::cout << std::string(id, ' ') << "Baby eagle " << id << " is eating using feeding pot " << pot_number << ".\n";
    }
    mutex_lock.Signal();
}

void BabyEagle::finish_eating() {
    mutex_lock.Wait();
    std::cout << std::string(id, ' ') << "Baby eagle " << id << " finishes eating.\n";
    mutex_lock.Signal();
}
