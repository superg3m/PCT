#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include "thread.h"
int empty_pots;
Semaphore * ep_lock;
Semaphore * feed;
Semaphore * retire;
Semaphore * fp;
Semaphore * food_ready_sem;
Semaphore * end_sem;
Semaphore * request;
int main(int argc, char * * argv) {
    if (argc != 4) {
        printf("invalid arg count: %d\n", argc);
        return - 1;
    }
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int t = atoi(argv[3]);
    char buf1[256];
    sprintf(buf1, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", n, m, t);
    write(1, buf1, strlen(buf1));
    write(1, "MAIN: Game Starts!!!!!\n", strlen("MAIN: Game Starts!!!!!\n"));
    ep_lock = new Semaphore("ep_lock", 1);
    feed = new Semaphore("feed", 0);
    retire = new Semaphore("retire", n);
    fp = new Semaphore("fp", m);
    end_sem = new Semaphore("end_sem", 0);
    food_ready_sem = new Semaphore("food_ready_sem", 0);
    request = new Semaphore("request", 1);
    empty_pots = m;
    BabyEagle * be_threads[n];
    MotherEagle * me_thread;
    me_thread = new MotherEagle(t, m, n);
    me_thread->Begin();
    for (int i = 0; i < n; i ++) {
        be_threads[i] = new BabyEagle(i + 1, m);
        be_threads[i]->Begin();
    }
    end_sem->Wait();
    return 0;
}
