#ifndef THREAD_H
#define THREAD_H
#include <semaphore.h>
#include <mutex>
#include <thread>
#include <condition_variable>
class MotherEagle {
    public: MotherEagle(int m, int feedings);
    void mother_eagle_thread();
    void goto_sleep();
    void wake_up(int id);
    void food_ready();
    void retire();
    bool isAllPotsFull();
    void setAllPotsFull(bool status);
    int getPots() const;
    bool isRetiring() const;
    std::thread thread;
    private: int pots;
    int feedings;
    const int initialFeedings;
    std::mutex mtx;
    std::condition_variable cv;
    bool allPotsFull;
    bool retiring;
    int wokenUpBy;
};
class BabyEagle {
    public: BabyEagle(int id, MotherEagle * mother);
    void baby_eagle_thread();
    void ready_to_eat();
    void finish_eating();
    std::thread thread;
    private: int id;
    MotherEagle * mother;
    std::mutex mtx;
    std::condition_variable cv;
    static std::mutex cout_mtx;
};
#endif
