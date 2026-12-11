#include "thread.h"
#include <iostream>
#include <cstdlib>
using namespace std;
int main(int argc, char * argv[]) {
    if (argc != 4) {
        cerr << "Usage: ./prog4 <m> <n> <t>" << endl;
        return 1;
    }
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int t = atoi(argv[3]);
    if (m <= 0 || m > n || n > 20 || t <= 0) {
        cerr << "Invalid input. Ensure 0 < m <= n <= 20 and t > 0." << endl;
        return 1;
    }
    MotherEagle mother(t, m);
    mother.Begin();
    BabyEagle * babyEagles[n];
    for (int i = 0; i < n; i ++) {
        babyEagles[i] = new BabyEagle(i + 1);
        babyEagles[i]->Begin();
    }
    mother.Join();
    for (int i = 0; i < n; i ++) {
        babyEagles[i]->Join();
        delete babyEagles[i];
    }
    outputLock.Lock();
    cout << "MAIN: Game ends!!!!!" << endl;
    outputLock.Unlock();
    return 0;
}
