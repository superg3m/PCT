using namespace std;
#include <ThreadClass.h>
#include "thread.h"
#include <stdio.h>
#include <unistd.h>
#include <iostream>
#include <string.h>
int main(int argv, char * * argc) {
    char buf[256];
    int bufCount;
    int m, n, t;
    int * openPot;
    Mother * mother;
    if (argv >= 4) {
        m = atoi(argc[1]);
        if (m == 0) {
            m = 10;
        }
        n = atoi(argc[2]);
        if (n == 0) {
            n = 10;
        }
        t = atoi(argc[3]);
        if (t == 0) {
            t = 10;
        }
    } else {
        bufCount = sprintf(buf, "MAIN: invalid arguments");
        write(1, buf, bufCount);
        return - 1;
    }
    babyEagle * baby[n];
    openPot =(int *) malloc(sizeof(int) * m);
    for (int i = 0; i < m; i ++) {
        openPot[i] = 0;
    }
    bufCount = sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings\n", n, m, t);
    write(1, buf, bufCount);
    bufCount = sprintf(buf, "MAIN: Game starts!!\n");
    write(1, buf, bufCount);
    for (int i = 0; i < n; i ++) {
        baby[i] = new babyEagle(m, openPot, i + 1, t);
        baby[i]->Begin();
    }
    mother = new Mother(m, openPot, t);
    mother->Begin();
    mother->Join();
    free(openPot);
    return 0;
}
