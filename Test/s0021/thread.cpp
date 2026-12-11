#include "thread.h"
#include <iostream>
#include <chrono>
#include <random>
std::mutex BabyEagle::cout_mtx;
MotherEagle::MotherEagle(int m, int t) : pots(m), feedings(t), initialFeedings(t), allPotsFull(false), retiring(false), wokenUpBy(- 1) {
    thread = std::thread(& MotherEagle::mother_eagle_thread, this);
    std::cout << "Mother eagle started.\n";
}

int MotherEagle::getPots() const {
    return pots;
}

bool MotherEagle::isRetiring() const {
    return retiring;
}

void MotherEagle::mother_eagle_thread() {
    while (feedings > 0) {
        goto_sleep();
        std::this_thread::sleep_for(std::chrono::seconds(rand() % 5 + 1));
        food_ready();
        -- feedings;
    }
    std::cout << "called retire\n";
    retire();
}

void MotherEagle::goto_sleep() {
    std::unique_lock<std::mutex> lock(mtx);
    wokenUpBy = - 1;
    while (! retiring && allPotsFull) {
        cv.wait(lock);
    }
    if (! retiring) {
        std::cout << "Mother eagle takes a nap\n";
    }
}

void MotherEagle::wake_up(int id) {
    std::unique_lock<std::mutex> lock(mtx);
    if (! retiring && wokenUpBy == - 1) {
        wokenUpBy = id;
        std::cout << "Mother eagle is awoke by baby eagle " << id << " and starts preparing food.\n";
        allPotsFull = false;
        cv.notify_all();
    }
}

void MotherEagle::food_ready() {
    std::unique_lock<std::mutex> lock(mtx);
    if (! retiring) {
        std::cout << "Mother eagle says \"Feeding (" <<(initialFeedings - feedings) << ")\"\n";
        std::this_thread::sleep_for(std::chrono::seconds(rand() % 5 + 1));
        allPotsFull = true;
        cv.notify_all();
    }
}

void MotherEagle::retire() {
    {
        std::unique_lock<std::mutex> lock(mtx);
        retiring = true;
        allPotsFull = true;
        cv.notify_all();
    }
    if (thread.joinable()) {
        try {
            thread.join();
        }
        catch (const std::system_error & e) {
            std::cerr << "Error while joining the mothe eagle thread: " << e.what() << "\n";
        }
    }
    std::cout << "Mother eagle retires after serving " << initialFeedings - feedings << " feedings. Game ends!!!\n";
}

bool MotherEagle::isAllPotsFull() {
    std::unique_lock<std::mutex> lock(mtx);
    return allPotsFull;
}

void MotherEagle::setAllPotsFull(bool status) {
    std::unique_lock<std::mutex> lock(mtx);
    allPotsFull = status;
    cv.notify_all();
}

BabyEagle::BabyEagle(int id, MotherEagle * mother) : id(id), mother(mother) {
    thread = std::thread(& BabyEagle::baby_eagle_thread, this);
    for (int i = 0; i < id; ++ i) {
        std::cout << " ";
    }
    std::cout << "Baby eagle " << id << " started.\n";
}

void BabyEagle::baby_eagle_thread() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(rand() % 5 + 1));
        for (int i = 0; i < id; ++ i) {
            std::cout << " ";
        }
        std::cout << "Baby Eagle " << id << " is ready to eat.\n";
        std::this_thread::sleep_for(std::chrono::seconds(rand() % 5 + 1));
        ready_to_eat();
        std::this_thread::sleep_for(std::chrono::seconds(rand() % 5 + 1));
        finish_eating();
    }
}

void BabyEagle::ready_to_eat() {
    std::unique_lock<std::mutex> lock(mtx);
    if (! mother->isAllPotsFull()) {
        for (int i = 0; i < id; ++ i) {
            std::cout << " ";
        }
        std::cout << "Baby eagle " << id << " sees all feeding pots are empty and wakes up the mother.\n";
        mother->wake_up(id);
    } while (! mother->isAllPotsFull()) {
        cv.wait(lock);
    }
    if (mother->isAllPotsFull() && ! mother->isRetiring()) {
        int feedingPot = rand() % mother->getPots() + 1;
        for (int i = 0; i < id; ++ i) {
            std::cout << " ";
        }
        std::cout << "Baby Eagle " << id << " is eating using feeding pot " << feedingPot << ".\n";
    }
}

void BabyEagle::finish_eating() {
    std::unique_lock<std::mutex> lock(mtx);
    for (int i = 0; i < id; ++ i) {
        std::cout << " ";
    }
    std::cout << "Baby Eagle " << id << " finishes eating.\n";
    mother->setAllPotsFull(false);
    cv.notify_all();
}
