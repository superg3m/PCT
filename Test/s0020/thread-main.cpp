#include <ThreadClass.h>
#include <iostream>
#include "thread.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <vector>
#include <cmath>
#include <sys/wait.h>
#include <mutex>
using namespace std;
int main(int argc, char * argv[]) {
    int n;
    int b;
    int feedings;
    char buf[100];
    n = atoi(argv[1]);
    b = atoi(argv[2]);
    feedings = atoi(argv[3]);
    if (n == 0) n = 10;
    if (b == 0) b = 10;
    if (feedings == 0) feedings = 10;
    sprintf(buf, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", b, n, feedings);
    write(1, buf, strlen(buf));
    pots.resize(n);
    sprintf(buf, "MAIN: Game starts!!!!!\n");
    write(1, buf, strlen(buf));
    Mother * mom = new Mother(feedings);
    Baby * * babies = new Baby *[b];
    for (int j = 1; j <= b; j ++) {
        babies[j] = new Baby(j);
        babies[j]->Begin();
    }
    mom->Begin();
    mom->Join();
    sprintf(buf, "Mother eagle retires after %d feedings. Game is over!!!\n", feedings);
    write(1, buf, strlen(buf));
    Exit();
    return 0;
}
