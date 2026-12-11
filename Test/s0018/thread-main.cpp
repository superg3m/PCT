#include "thread.h"
Semaphore * mom[1];
int main(int argc, char * argv[]) {
    int m, n, t = 0;
    m = atoi(argv[1]);
    n = atoi(argv[2]);
    t = atoi(argv[3]);
    baby * babies[n];
    mother * mom[1];
    cout << "MAIN:  There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << endl;
    cout << "MAIN:  Game starts!!!!!" << endl;
    mom[1] = new mother(m, t);
    mom[1]->Begin();
    for (int i = 1; i <= n; i ++) {
        babies[i] = new baby(i);
        babies[i]->Begin();
    }
    for (int i = 1; i <= n; i ++) {
        babies[i]->Join();
    }
    mom[1]->Join();
    cout << "Mother eagle retires after serving " << t << " feedings. Game ends!!!" << endl;
    Exit();
}
