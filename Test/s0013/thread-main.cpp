#include "thread.h"
#include <stdio.h>
#include <string.h>
int main(int argc, char * argv[]) {
    char buf[128];
    BabyEagleThread * babyeaglethread;
    MotherEagleThread * mothereaglethread;
    int m = atoi(argv[1]);
    if (m == 0) {
        m = 10;
    }
    int n = atoi(argv[2]);
    if (n == 0) {
        n = 10;
    }
    int t = atoi(argv[3]);
    if (t == 0) {
        t = 10;
    }
    sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", n, m, t);
    write(1, buf, strlen(buf));
    sprintf(buf, "MAIN: Game starts!!!\n", n, m, t);
    write(1, buf, strlen(buf));
    feedingPots = 0;
    over = false;
    Pots = new Semaphore("Pots", 1);
    PotLock = new Semaphore("PotLock", 1);
    Wake = new Semaphore("Wake", 0);
    WakeLock = new Semaphore("WakeLock", 1);
    mothereaglethread = new MotherEagleThread(m, t);
    mothereaglethread->Begin();
    for (int i = 1; i <= n; i ++) {
        babyeaglethread = new BabyEagleThread(i);
        babyeaglethread->Begin();
    }
    mothereaglethread->Join();
    for (int i = 0; i < n; i ++) {
        babyeaglethread->Join();
    }
    Exit();
}
