#include <ThreadClass.h>
#include <cstdlib>
#include <stdlib.h>
#include <cstdio>
#include <unistd.h>
#include "thread.h"
using namespace std;
int main(int argc, char * argv[]) {
    if (argc != 4) {
        return - 1;
    }
    int m, n, t;
    m = atoi(argv[1]);
    n = atoi(argv[2]);
    t = atoi(argv[3]);
    if (m == 0) m = 10;
    if (n == 0) n = 10;
    if (t == 0) t = 10;
    char buff[1000];
    sprintf(buff, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", n, m, t);
    safe_write(buff);
    safe_write("MAIN: Game starts!!!!!\n");
    Mother mother(m, n, t);
    mother.Begin();
    Eagle * * baby_eagles;
    baby_eagles = new Eagle *[n];
    for (int i = 0; i < n; i ++) {
        baby_eagles[i] = new Eagle(i + 1, & mother);
        baby_eagles[i]->Begin();
    }
    mother.terminated->Wait();
    safe_write("MAIN: HERE!!!!!\n");
    mother.Join();
    for (int i = 0; i < n; i ++) {
        baby_eagles[i]->Join();
        delete baby_eagles[i];
    }
    delete[] baby_eagles;
    return 0;
}
