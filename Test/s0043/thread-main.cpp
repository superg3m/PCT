#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <cmath>
#include "thread.h"
int m = 0;
int n = 0;
int t = 0;
int main(int argc, char * argv[]) {
    char buf[256];
    m = atoi(argv[1]);
    n = atoi(argv[2]);
    t = atoi(argv[3]);
    if (m == 0) {
        m = 10;
    }
    if (n == 0) {
        n = 10;
    }
    if (t == 0) {
        t = 10;
    }
    sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", n, m, t);
    std::cout << buf;
    sprintf(buf, "MAIN: Game starts!\n");
    std::cout << buf;
    babyEagle * eagles[n];
    for (int i = 0; i < n; i ++) {
        eagles[i] = new babyEagle(i + 1);
        eagles[i]->Begin();
        sprintf(buf, "Baby eagle %d started.\n", i + 1);
        std::cout << std::string(i + 1, ' ') << buf;
    }
    motherEagle * mother = new motherEagle();
    mother->Begin();
    sprintf(buf, "Mother eagle started.\n");
    std::cout << buf;
    for (int i = 0; i < n; i ++) {
        eagles[i]->Join();
    }
    mother->Join();
    exit(0);
}
