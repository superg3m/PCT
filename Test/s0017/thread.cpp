#include "thread.h"
#include <iostream>
MotherEagle::MotherEagle(int m, int t) : mother_sleep("MotherSleep", 0), pots_ready("PotsReady", 0), mutex("Mutex"), pots(m), feedings_left(t), pots_remaining(0), terminated(false) {
}

void MotherEagle::ThreadFunc() {
    std::stringstream msg;
    msg << "Mother eagle started.\n";
    std::cout << msg.str();
    while (feedings_left > 0) {
        goto_sleep();
        food_ready();
    }
    terminated = true;
}

void MotherEagle::goto_sleep() {
    std::stringstream msg;
    msg << "Mother eagle takes a nap.\n";
    std::cout << msg.str();
    mother_sleep.Wait();
}

void MotherEagle::food_ready() {
    Delay();
    std::stringstream msg;
    msg << "Mother eagle says \"Feeding (" <<(pots - feedings_left + 1) << ")\"\n";
    std::cout << msg.str();
    mutex.Lock();
    pots_remaining = pots;
    mutex.Unlock();
    for (int i = 0; i < pots; i ++) {
        pots_ready.Signal();
        msg.str("");
        msg << "Mother eagle refills pot " << i + 1 << "\n";
        std::cout << msg.str();
    }
    feedings_left --;
}

bool MotherEagle::is_terminated() const {
    return terminated;
}

BabyEagle::BabyEagle(int id, MotherEagle * mother) : id(id), mother(mother) {
}

void BabyEagle::ThreadFunc() {
    std::stringstream msg;
    msg << id_indent() << "Baby eagle " << id << " started.\n";
    std::cout << msg.str();
    while (true) {
        Delay();
        if (mother->is_terminated()) break;
        ready_to_eat();
        msg.str("");
        msg << id_indent() << "Baby eagle " << id << " is eating.\n";
        std::cout << msg.str();
        Delay();
        finish_eating();
    }
    msg.str("");
    msg << id_indent() << "Baby eagle " << id << " finished final eating and is leaving.\n";
    std::cout << msg.str();
}

void BabyEagle::ready_to_eat() {
    mother->mutex.Lock();
    if (mother->pots_remaining == 0 && ! mother->is_terminated()) {
        std::stringstream msg;
        msg << id_indent() << "Baby eagle " << id << " sees all feeding pots are empty and wakes up the mother.\n";
        std::cout << msg.str();
        mother->mother_sleep.Signal();
    }
    mother->mutex.Unlock();
    if (! mother->is_terminated()) {
        mother->pots_ready.Wait();
        std::stringstream msg;
        msg << id_indent() << "Baby eagle " << id << " received access to a pot.\n";
        std::cout << msg.str();
        mother->mutex.Lock();
        mother->pots_remaining --;
        mother->mutex.Unlock();
    }
}

void BabyEagle::finish_eating() {
    std::stringstream msg;
    msg << id_indent() << "Baby eagle " << id << " finishes eating.\n";
    std::cout << msg.str();
}

std::string BabyEagle::id_indent() {
    std::stringstream spaces;
    for (int i = 0; i<id; i ++) {
        spaces << " ";
    }
    return spaces.str();
}
