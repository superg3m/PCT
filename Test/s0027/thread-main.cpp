#include <stdio.h>
#include <stdlib.h>
#include "thread.h"
#include <ThreadClass.h>
int main(int argc, char * argv[]) {
    if (argc != 4) {
        printf("Usage: %s <number of feeding pots> <number of baby eagles> <number of feedings>\n", argv[0]);
        exit(1);
    }
    m = atoi(argv[1]);
    n = atoi(argv[2]);
    t = atoi(argv[3]);
    feedingsLeft = t;
    motherRetired = false;
    potsLeft = 0;
    wakingEagleID = - 1;
    motherAwoken = false;
    printf("MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", n, m, t);
    printf("MAIN: Game starts!!!!!\n");
    BabyEagle * babyEagles[n];
    for (int i = 0; i < n; i ++) {
        babyEagles[i] = new BabyEagle(i + 1);
        babyEagles[i]->Begin();
    }
    MotherEagle * mother = new MotherEagle(t);
    mother->Begin();
    mother->Join();
    for (int i = 0; i < n; i ++) {
        babyEagles[i]->Join();
    }
    printf("MAIN: All baby eagles have exited. Program ends.\n");
    return 0;
}
