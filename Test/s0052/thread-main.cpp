#include <cmath>
#include <sstream>
#include <iostream>
using namespace std;
#include "thread.h"
#include <ThreadClass.h>
int main(int argc, char * argv[]) {
    if (argc != 4) {
        cout << "Sufficent args not provided\n";
        return 0;
    }
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int t = atoi(argv[3]);
    int pots = 0;
    cout << "main ran!\n m = " << m << ", n = " << n << ", t = " << t << endl;
    Mama * mama = new Mama(m, t);
    Baby * babies[n];
    for (int i = 0; i < n; i ++) {
        babies[i] = new Baby(i + 1);
    }
    mama->Begin();
    for (int i = 0; i < n; i ++) {
        babies[i]->Begin();
    }
    mama->Join();
}
