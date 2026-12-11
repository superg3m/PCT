#include <iostream>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "thread.h"
int m;
int n;
int t;
int b;
int food;
bool retire = false;
Semaphore * Queue;
Semaphore * Wake;
Semaphore * Ready;
Semaphore * Race;
int main(int argc, char * argv[]) {
    char buffer[1024];
    m = atoi(argv[1]);
    n = atoi(argv[2]);
    t = atoi(argv[3]);
    food = 0;
    if (m == 0) {
        m = 10;
    }
    if (n == 0) {
        n = 10;
    }
    Queue = new Semaphore("", 0);
    Wake = new Semaphore("", 0);
    Ready = new Semaphore("", 0);
    Race = new Semaphore("", 1);
    sprintf(buffer, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", m, n, t);
    write(1, buffer, strlen(buffer));
    sprintf(buffer, "MAIN: Game starts!!!!!\n");
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    MotherEagle Momma(t);
    Momma.Begin();
    BabyEagle * Babies[n];
    for (int i = 1; i <= n; i ++) {
        Babies[i] = new BabyEagle(i);
        Babies[i]->Begin();
    }
    Momma.Join();
    for (int i = 1; i <= n; i ++) {
        Babies[i]->Join();
    }
    sprintf(buffer, "Mother eagle retires after serving %d feedings. Game is over!!!\n", t);
    write(1, buffer, strlen(buffer));
    memset(buffer, 0, sizeof(buffer));
    return 0;
}
