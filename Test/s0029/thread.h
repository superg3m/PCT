#pragma once
#include <memory>
#include <string>
#include <vector>
#include <ThreadClass.h>
struct locked_int {
    Mutex * lock = new Mutex();
    int value;
    locked_int(int value = 0) {
        this->value = value;
    }
    void increment() {
        lock->Lock();
        value ++;
        lock->Unlock();
        return;
    }
    void decrement() {
        lock->Lock();
        value --;
        lock->Unlock();
        return;
    }
    void set(int val) {
        lock->Lock();
        this->value = val;
        lock->Unlock();
        return;
    }
};
enum feeding_pot {
    EMPTY, EATING, FULL
};
class BabyEagleThread : public Thread {
    public: BabyEagleThread(unsigned int id, std::shared_ptr<std::vector<feeding_pot>> pots);
    private: void ThreadFunc();
    bool ready_to_eat();
    void finish_eating();
    unsigned int id;
    int eating_pot = - 1;
    std::shared_ptr<std::vector<feeding_pot>> pots;
    std::string print_prefix = "";
};
class MotherEagleThread : public Thread {
    public: MotherEagleThread(std::shared_ptr<std::vector<feeding_pot>> pots);
    private: void ThreadFunc();
    void goto_sleep();
    void food_ready();
    std::shared_ptr<std::vector<feeding_pot>> pots;
    unsigned int meals_provided;
};
template<typename ... Args> int kprintf(const std::string & format, Args ... args);
template<typename ... Args> int kprintfd(const int fd, const std::string & format, Args ... args);
