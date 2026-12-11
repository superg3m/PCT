#include <cstdlib>
#include <cstdio>
#include <unistd.h>
#include <cstring>
#include "thread.h"
int main(int argc, char * argv[]) {
    if (argc != 4) return 1;
    int pots = atoi(argv[1]) ?: 10;
    int babies = atoi(argv[2]) ?: 10;
    int feeds = atoi(argv[3]) ?: 10;
    printf("There are %d baby eagles, %d feeding pots, and %d feedings.\n", babies, pots, feeds);
    printf("Game starts!!!!!\n          ......\n");
    MotherThread * mother = new MotherThread(pots, babies, feeds);
    BabyThread * babyThreads[babies];
    for (int i = 0; i < babies; ++ i) {
        babyThreads[i] = new BabyThread(i + 1);
        babyThreads[i]->Begin();
    }
    mother->Begin();
    mother->Join();
    for (int i = 0; i < babies; ++ i) {
        babyThreads[i]->Join();
    }
    printf("Mother eagle retires after serving %d feedings. Game ends!!!\n", feeds);
    return 0;
}
