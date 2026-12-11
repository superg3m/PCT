#include <iostream>
#include "thread.h"
#include <string.h>
int main(int argc, char * argv[]) {
    char output[200];
    if (argc < 4) {
        sprintf(output, "Not enough arguments\n");
        write(1, output, strlen(output));
        exit(1);
    }
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int t = atoi(argv[3]);
    if (!(0 < m && m <= n) &&(t>0)) {
        sprintf(output, "Invalid arguments\n");
        write(1, output, strlen(output));
        exit(1);
    }
    sprintf(output, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", n, m, t);
    write(1, output, strlen(output));
    int * feedingPots = new int[m];
    for (int i = 0; i < m; i ++) feedingPots[i] = 0;
    MotherEagle * motherEagle = new MotherEagle(t, feedingPots, m, n);
    BabyEagle * babyEagles[n];
    for (int i = 0; i < n; i ++) {
        babyEagles[i] = new BabyEagle(i + 1, feedingPots, m);
    }
    sprintf(output, "MAIN: Game starts!!!!!\n");
    write(1, output, strlen(output));
    motherEagle->Begin();
    for (int i = 0; i < n; i ++) {
        babyEagles[i]->Begin();
    }
    for (int i = 0; i < n; i ++) {
        babyEagles[i]->Join();
        delete babyEagles[i];
    }
    motherEagle->Join();
    delete motherEagle;
    delete[] feedingPots;
    sprintf(output, "Mother eagle retires after serving %d feedings. Game is over!!!\n", t);
    write(1, output, strlen(output));
    Exit();
    return 0;
}
