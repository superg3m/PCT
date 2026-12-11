#include <iostream>
#include <math.h>
#include <ThreadClass.h>
#include "thread.h"
#include <fstream>
#include <cstring>
using namespace std;
int main(int argc, char * * argv) {
    char msg[100];
    char text[100];
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int t = atoi(argv[3]);
    if (m == 0) {
        m = 10;
    }
    if (n == 0) {
        n = 10;
    }
    if (t == 0) {
        t = 10;
    }
    sprintf(text, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings \n", n, m, t);
    write(1, text, strlen(text));
    sprintf(text, "MAIN: Game starts!!!!! \n");
    write(1, text, strlen(text));
    int feedVal = 0;
    int * feedcount = & feedVal;
    int wakerVal = - 1;
    int * waker = & wakerVal;
    int potVal = 0;
    int * pot = & potVal;
    int potFVal = m;
    int * potFinished = & potFVal;
    Baby * * Bthread;
    Bthread =(Baby * *) malloc(sizeof(Baby *));
    for (int i = 0; i < n; i ++) {
        Bthread[i] =(Baby *) malloc(sizeof(Baby *) * n);
    }
    for (int j = 0; j < n; j ++) {
        Bthread[j] = new Baby(j, m, t, waker, feedcount, pot, potFinished);
        Bthread[j]->Begin();
    }
    Mother * Mthread;
    Mthread = new Mother(m, t, n, feedcount, waker, pot, potFinished);
    Mthread->Begin();
    for (int v = 0; v < n; v ++) {
        Bthread[v]->Join();
    }
    Mthread->Join();
    free(Bthread);
    Exit();
}
