#include "thread.h"
int momWentToGetMilkAndNeverCameHome = 0;
void Mother::ThreadFunc() {
    Thread::ThreadFunc();
    sprintf(buf, "Mother eagle started.\n");
    write(1, buf, strlen(buf));
    int round = 0;
    while (round < feedings) {
        goto_sleep();
        for (int i = 0; i<(rand() % 20); i ++) {
            Delay();
        }
        food_ready();
        sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", round + 1);
        write(1, buf, strlen(buf));
        for (int i = 0; i<(rand() % 20); i ++) {
            Delay();
        }
        round ++;
    }
    for (int i = 0; i<potCount; i ++) {
        BabysEating->Wait();
    }
    momWentToGetMilkAndNeverCameHome = 1;
    sprintf(buf, "Mother eagle retires after serving %d feedings. Game ends!!!\n", feedings);
    write(1, buf, strlen(buf));
    Exit();
}

void Baby::ThreadFunc() {
    Thread::ThreadFunc();
    sprintf(buf, "%*cBaby eagle %d started.\n", babyID, spc, babyID);
    write(1, buf, strlen(buf));
    while (true) {
        Delay();
        ready_to_eat();
        for (int i = 0; i<(rand() % 20); i ++) {
            Delay();
        }
        finish_eating();
    }
}
