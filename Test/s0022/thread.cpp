#include "thread.h"
#include <ThreadClass.h>
#include <cstdio>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <mutex>
extern int feeding_pots, feed_count, pots_filled;
extern Semaphore pot_mutex, mother_sleep, pots_available;
extern bool game_over;
std::mutex print_mutex;
std::mutex wake_up_mutex;
Semaphore refill_complete("refill_complete", 0);
bool mother_awake = false;
void RandomDelay() {
    int delay_time =(rand() % 5 + 1) * 100000;
    usleep(delay_time);
}

Mother::Mother(int feedings) : totalFeedings(feedings) {
}

void Mother::goto_sleep() {
    mother_sleep.Wait();
}

void Mother::food_ready() {
    pot_mutex.Wait();
    feed_count ++;
    pots_filled = feeding_pots;
    {
        std::lock_guard<std::mutex> guard(print_mutex);
        char buffer[256];
        int len = snprintf(buffer, sizeof(buffer), "Mother eagle says \"Feeding (%d)\"\n", feed_count);
        write(STDOUT_FILENO, buffer, len);
    }
    mother_awake = false;
    for (int i = 0; i < feeding_pots; i ++) {
        pots_available.Signal();
    }
    for (int i = 0; i < feeding_pots; i ++) {
        refill_complete.Signal();
    }
    pot_mutex.Signal();
}

void Mother::ThreadFunc() {
    {
        std::lock_guard<std::mutex> guard(print_mutex);
        char buffer[256];
        int len = snprintf(buffer, sizeof(buffer), "Mother eagle started.\n");
        write(STDOUT_FILENO, buffer, len);
    } while (feed_count < totalFeedings) {
        goto_sleep();
        {
            std::lock_guard<std::mutex> guard(print_mutex);
            char buffer[256];
            int len = snprintf(buffer, sizeof(buffer), "Mother eagle is awoken and starts preparing food.\n");
            write(STDOUT_FILENO, buffer, len);
        }
        RandomDelay();
        food_ready();
        {
            std::lock_guard<std::mutex> guard(print_mutex);
            char buffer[256];
            int len = snprintf(buffer, sizeof(buffer), "Mother eagle takes a nap.\n");
            write(STDOUT_FILENO, buffer, len);
        }
    }
    game_over = true;
    for (int i = 0; i < feeding_pots; i ++) {
        pots_available.Signal();
        refill_complete.Signal();
    }
    Exit();
}

Baby::Baby(int id, int feedings) : babyNum(id), feedingNum(feedings) {
}

void Baby::ready_to_eat() {
    if (game_over) return;
    pot_mutex.Wait();
    bool need_to_wake =(pots_filled == 0 && feed_count < feedingNum && ! game_over);
    pot_mutex.Signal();
    if (need_to_wake) {
        std::lock_guard<std::mutex> wake_guard(wake_up_mutex);
        if (! mother_awake && ! game_over) {
            mother_awake = true;
            mother_sleep.Signal();
        }
    }
    refill_complete.Wait();
    if (game_over) return;
    pots_available.Wait();
    pot_mutex.Wait();
    if (pots_filled > 0) {
        pots_filled --;
    }
    pot_mutex.Signal();
    std::lock_guard<std::mutex> guard(print_mutex);
    char buffer[256];
    int len = snprintf(buffer, sizeof(buffer), "%*sBaby eagle %d is ready to eat.\n", babyNum, "", babyNum);
    write(STDOUT_FILENO, buffer, len);
}

void Baby::finish_eating() {
    std::lock_guard<std::mutex> guard(print_mutex);
    char buffer[256];
    int len = snprintf(buffer, sizeof(buffer), "%*sBaby eagle %d finishes eating.\n", babyNum, "", babyNum);
    write(STDOUT_FILENO, buffer, len);
    pots_available.Signal();
}

void Baby::ThreadFunc() {
    {
        std::lock_guard<std::mutex> guard(print_mutex);
        char buffer[256];
        int len = snprintf(buffer, sizeof(buffer), "%*sBaby eagle %d started.\n", babyNum, "", babyNum);
        write(STDOUT_FILENO, buffer, len);
    } while (! game_over && feed_count < feedingNum) {
        RandomDelay();
        ready_to_eat();
        RandomDelay();
        finish_eating();
    }
    Exit();
}
