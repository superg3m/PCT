#include "thread.h"
#include <chrono>
#include <random>
#include <cstdio>
#include <unistd.h>
#include <string.h>
sem_t mother_sleep;
sem_t food_ready;
sem_t pots_full;
pthread_mutex_t wake_mutex = PTHREAD_MUTEX_INITIALIZER;
MotherEagle::MotherEagle(int pots, int feedings) : m_feedings(feedings) {
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "Mother eagle started.\n");
    write(STDOUT_FILENO, buffer, strlen(buffer));
}

void MotherEagle::goto_sleep() {
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "Mother eagle takes a nap.\n");
    write(STDOUT_FILENO, buffer, strlen(buffer));
    sem_wait(& mother_sleep);
}

void MotherEagle::prepare_food() {
    static int feedingCount = 0;
    ++ feedingCount;
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "Mother eagle says \"Feeding (%d)\"\n", feedingCount);
    write(STDOUT_FILENO, buffer, strlen(buffer));
    sem_post(& food_ready);
}

void MotherEagle::retire() {
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "Mother eagle retires after serving %d feedings. Game is over!!!\n", m_feedings);
    write(STDOUT_FILENO, buffer, strlen(buffer));
}

BabyEagle::BabyEagle(int id) : id(id) {
}

int BabyEagle::get_id() const {
    return id;
}

void BabyEagle::start() {
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "%*sBaby eagle %d started.\n", id, "", id);
    write(STDOUT_FILENO, buffer, strlen(buffer));
}

void BabyEagle::ready_to_eat() {
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "%*sBaby eagle %d is ready to eat.\n", id, "", id);
    write(STDOUT_FILENO, buffer, strlen(buffer));
    pthread_mutex_lock(& wake_mutex);
    if (sem_trywait(& pots_full) == 0) {
        snprintf(buffer, sizeof(buffer), "%*sBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", id, "", id);
        write(STDOUT_FILENO, buffer, strlen(buffer));
        sem_post(& mother_sleep);
    }
    pthread_mutex_unlock(& wake_mutex);
}

void BabyEagle::start_eating(int pot_id) {
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "%*sBaby eagle %d is eating using feeding pot %d.\n", id, "", id, pot_id);
    write(STDOUT_FILENO, buffer, strlen(buffer));
}

void BabyEagle::finish_eating() {
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "%*sBaby eagle %d finishes eating.\n", id, "", id);
    write(STDOUT_FILENO, buffer, strlen(buffer));
    sem_post(& pots_full);
}
