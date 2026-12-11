#include "thread.h"
#include <unistd.h>
#include <algorithm>
#include <cstdio>
#include <ostream>
#include <string>
#include <random>
#include <memory>
#include <stdexcept>
#include <ThreadClass.h>
std::random_device rand_dev;
std::mt19937 gen(rand_dev());
std::uniform_int_distribution<> rand_int(1, 1000);
extern unsigned int m, t;
Mutex feeding_pot_lock;
Semaphore WantToEat("WantToEat", 0), MotherWake("MotherSleep", 0), MotherAsleep("AllowWake", 0), BabiesEating("BabiesEating", 0), GameEnd("GameEnd", 0);
bool end_game = false;
bool waiting_baby = false;
locked_int babies_alive, babies_eating;
unsigned int who_woke_me = 0;
BabyEagleThread::BabyEagleThread(unsigned int id, std::shared_ptr<std::vector<feeding_pot>> pots) {
    ThreadName.seekp(0, ios::beg);
    ThreadName << "Baby eagle " << id << std::ends;
    this->id = id;
    this->pots = pots;
    for (int i = 0; i<id; i ++) print_prefix = print_prefix + " ";
    print_prefix = print_prefix + ThreadName.str();
    babies_alive.value ++;
}

void BabyEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    kprintf("%s started.\n", print_prefix.c_str());
    while (! end_game) {
        Delay(rand_int(gen));
        if (ready_to_eat()) break;
        Delay(rand_int(gen));
        finish_eating();
    }
    babies_alive.lock->Lock();
    babies_alive.value --;
    if (babies_alive.value == 0) {
        GameEnd.Signal();
    }
    babies_alive.lock->Unlock();
    Exit();
}

bool BabyEagleThread::ready_to_eat() {
    kprintf("%s is ready to eat.\n", print_prefix.c_str());
    feeding_pot_lock.Lock();
    int pot_index = 0;
    for (auto pot : * pots) {
        if (pot == FULL) {
            eating_pot = pot_index;
            break;
        }
        pot_index ++;
    }
    if (eating_pot == - 1) {
        if (end_game) {
            feeding_pot_lock.Unlock();
            return true;
        }
        babies_eating.lock->Lock();
        if (babies_eating.value > 0) {
            waiting_baby = true;
            babies_eating.lock->Unlock();
            BabiesEating.Wait();
        } else {
            babies_eating.lock->Unlock();
        }
        MotherAsleep.Wait();
        kprintf("%s sees all feeding pots are empty and wakes up the mother.\n", print_prefix.c_str());
        who_woke_me = id;
        MotherWake.Signal();
        WantToEat.Wait();
        eating_pot = 0;
        waiting_baby = false;
    }
    kprintf("%s is eating using feeding pot %d.\n", print_prefix.c_str(), eating_pot + 1);
    pots->at(eating_pot) = EATING;
    babies_eating.increment();
    feeding_pot_lock.Unlock();
    return false;
}

void BabyEagleThread::finish_eating() {
    kprintf("%s finished eating.\n", print_prefix.c_str());
    pots->at(eating_pot) = EMPTY;
    eating_pot = - 1;
    babies_eating.lock->Lock();
    babies_eating.value --;
    if (waiting_baby && babies_eating.value == 0) {
        BabiesEating.Signal();
    }
    babies_eating.lock->Unlock();
    return;
}

MotherEagleThread::MotherEagleThread(std::shared_ptr<std::vector<feeding_pot>> pots) {
    ThreadName.seekp(0, ios::beg);
    ThreadName << "Mother eagle" << std::ends;
    meals_provided = 0;
    this->pots = pots;
}

void MotherEagleThread::ThreadFunc() {
    Thread::ThreadFunc();
    kprintf("%s started.\n", ThreadName.str());
    while (! end_game) {
        goto_sleep();
        Delay(rand_int(gen));
        food_ready();
        Delay(rand_int(gen));
    }
    GameEnd.Wait();
    kprintf("%s retires after serving %d feedings. Game is over!!!\n", ThreadName.str(), t);
    Exit();
}

void MotherEagleThread::goto_sleep() {
    kprintf("%s takes a nap.\n", ThreadName.str());
    MotherAsleep.Signal();
    MotherWake.Wait();
    kprintf("%s is awoke by baby eagle %d and starts preparing food.\n", ThreadName.str(), who_woke_me);
    return;
}

void MotherEagleThread::food_ready() {
    kprintf("%s says \"Feeding (%d)\"\n", ThreadName.str(), ++ meals_provided);
    end_game =(meals_provided == t);
    who_woke_me = 0;
    std::fill(pots->begin(), pots->end(), FULL);
    WantToEat.Signal();
    return;
}

template<typename ... Args> int kprintf(const std::string & format, Args ... args) {
    return kprintfd(STDOUT_FILENO, format, args ...);
}

template<typename ... Args> int kprintfd(const int fd, const std::string & format, Args ... args) {
    static Mutex print_mutex;
    print_mutex.Lock();
    int size_s = std::snprintf(nullptr, 0, format.c_str(), args ...) + 1;
    if (size_s <= 0) {
        throw std::runtime_error("Error during formatting.");
    }
    auto size = static_cast<size_t>(size_s);
    std::unique_ptr<char[]> buf(new char[size]);
    std::snprintf(buf.get(), size, format.c_str(), args ...);
    std::string formatted_string = std::string(buf.get(), buf.get() + size - 1);
    int ret = write(fd, formatted_string.c_str(), formatted_string.length());
    print_mutex.Unlock();
    return ret;
}
