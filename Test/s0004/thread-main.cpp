#include <iostream>
#include <cstdio>
#include <string>
#include <sstream>
#include <cmath>
#include <ThreadClass.h>
#include "thread.h"
int main(int argc, char * * argv) {
    int pats;
    int egle;
    int fred;
    stringstream buff;
    if (atoi(argv[1]) == 0) {
        pats = 10;
    } else {
        pats = atoi(argv[1]);
    }
    if (atoi(argv[2]) == 0) {
        egle = 10;
    } else {
        egle = atoi(argv[2]);
    }
    if (atoi(argv[3]) == 0) {
        fred = 10;
    } else {
        fred = atoi(argv[3]);
    }
    egle = atoi(argv[2]);
    fred = atoi(argv[3]);
    buff << "MAIN: There are " << egle << " baby eagles, " << pats << " feeding pots, and " << fred << " feedings.\n";
    cout << buff.str();
    buff.str("");
    MamaThread * mama;
    BabyThread * babies[egle];
    buff << "MAIN: Game starts!!!!!\n";
    cout << buff.str();
    buff.str("");
    mama = new MamaThread(pats, fred);
    mama->Begin();
    for (int i = 0; i < egle; i ++) {
        babies[i] = new BabyThread(i + 1);
        babies[i]->Begin();
    }
    mama->Join();
}
