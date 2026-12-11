#include "thread.h"
#include <cstdlib>
#include <pthread.h>
#include <iostream>
#include <cstdio>
#include <unistd.h>
#include <string.h>
#include <vector>
struct MotherArgs {
    MotherEagle * mother;
    int feedings;
};
void * mother_thread(void * arg) {
    MotherArgs * args =(MotherArgs *) arg;
    MotherEagle * mother = args->mother;
    int feedings = args->feedings;
    for (int i = 0; i < feedings; i ++) {
        mother->goto_sleep();
        sleep(rand() % 3 + 1);
        mother->prepare_food();
    }
    return nullptr;
}

void * baby_thread(void * arg) {
    BabyEagle * baby =(BabyEagle *) arg;
    while (true) {
        baby->start();
        baby->ready_to_eat();
        int pot_id = baby->get_id();
        baby->start_eating(pot_id);
        sleep(rand() % 3 + 1);
        baby->finish_eating();
    }
    return nullptr;
}

int main(int argc, char * argv[]) {
    int m = argc > 1 ? atoi(argv[1]) : 10;
    int n = argc > 2 ? atoi(argv[2]) : 10;
    int t = argc > 3 ? atoi(argv[3]) : 10;
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\nMAIN: Game starts!!!!!\n", n, m, t);
    write(STDOUT_FILENO, buffer, strlen(buffer));
    sem_init(& mother_sleep, 0, 0);
    sem_init(& food_ready, 0, 0);
    sem_init(& pots_full, 0, m);
    pthread_t mother_tid;
    std::vector<pthread_t> baby_tids(n);
    MotherEagle mother(m, t);
    std::vector<BabyEagle> babies;
    MotherArgs mother_args = {
        & mother, t
    };
    for (int i = 0; i < n; i ++) {
        babies.emplace_back(i);
    }
    pthread_create(& mother_tid, nullptr, mother_thread, & mother_args);
    for (int i = 0; i < n; i ++) {
        pthread_create(& baby_tids[i], nullptr, baby_thread, & babies[i]);
    }
    pthread_join(mother_tid, nullptr);
    for (auto & tid : baby_tids) {
        pthread_cancel(tid);
        pthread_join(tid, nullptr);
    }
    mother.retire();
    sem_destroy(& mother_sleep);
    sem_destroy(& food_ready);
    sem_destroy(& pots_full);
    return 0;
}
