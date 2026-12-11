#include <iostream>
using namespace std;
#include <cmath>
#include "thread.h"
int main(int argc, char * * argv) {
    int m, n, t;
    m = atoi(argv[1]);
    n = atoi(argv[2]);
    t = atoi(argv[3]);
    if (m > n) {
        cout << "m needs to be less than n" << endl;
        exit(1);
    }
    if (m <= 0) m = 10;
    if (n <= 0) n = 10;
    if (t <= 0) t = 10;
    babyThread * * Run =(babyThread * *) malloc(n * sizeof(babyThread *));
    for (int i = 0; i < n; i ++) {
        Run[i] = new babyThread(m, i + 1);
        Run[i]->Begin();
    }
    motherThread * mother = new motherThread(m, t);
    mother->Begin();
    mother->Join();
    exit(1);
}
