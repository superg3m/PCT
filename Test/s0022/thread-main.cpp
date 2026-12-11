#include "thread.h"
#include <cstdio>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
int feeding_pots;
int feed_count = 0;
int pots_filled = 0;
bool game_over = false;
Semaphore pot_mutex("pot_mutex", 1);
Semaphore mother_sleep("mother_sleep", 0);
Semaphore pots_available("pots_available", 0);
int main(int argc, char * argv[]) {
    srand(time(NULL));
    if (argc != 4) {
        char buffer[256];
        int len = snprintf(buffer, sizeof(buffer), "Usage: %s <feeding_pots> <baby_eagles> <feedings>\n", argv[0]);
        write(STDOUT_FILENO, buffer, len);
        return 1;
    }
    feeding_pots = atoi(argv[1]);
    int baby_eagles = atoi(argv[2]);
    int feedings = atoi(argv[3]);
    if (feeding_pots == 0) {
        feeding_pots = 10;
    }
    if (baby_eagles == 0) {
        baby_eagles = 10;
    }
    if (feedings == 0) {
        feedings = 10;
    }
    Mother mother_thread(feedings);
    mother_thread.Begin();
    Baby * baby_threads[baby_eagles];
    for (int i = 0; i < baby_eagles; i ++) {
        baby_threads[i] = new Baby(i + 1, feedings);
        baby_threads[i]->Begin();
    }
    mother_thread.Join();
    for (int i = 0; i < baby_eagles; i ++) {
        baby_threads[i]->Join();
        delete baby_threads[i];
    }
    char buffer[256];
    int len = snprintf(buffer, sizeof(buffer), "Mother eagle retires after serving %d feedings. Game is over!!!\n", feedings);
    write(STDOUT_FILENO, buffer, len);
    return 0;
}
