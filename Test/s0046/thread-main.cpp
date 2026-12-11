#include "thread.h"
#include <iostream>
#include <cstdlib>
using namespace std;
int main(int argc, char * argv[]) {
    if (argc != 4) {
        cerr << "Usage: " << argv[0] << " m n t" << endl;
        exit(1);
    }
    m = atoi(argv[1]);
    int n = atoi(argv[2]);
    t = atoi(argv[3]);
    if (m == 0) m = 10;
    if (n == 0) n = 10;
    if (t == 0) t = 10;
    cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << endl;
    cout << "MAIN: Game starts!!!!!" << endl;
    MotherEagleThread motherEagle(m, n, t);
    motherEagle.Begin();
    BabyEagleThread * babyEagles[n];
    for (int i = 0; i < n; i ++) {
        babyEagles[i] = new BabyEagleThread(i + 1);
        babyEagles[i]->Begin();
    }
    motherEagle.Join();
    for (int i = 0; i < n; i ++) {
        babyEagles[i]->Join();
    }
    return 0;
}
