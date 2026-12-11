#include "thread.h"
#include <iostream>
Semaphore * pots_sem;
Semaphore * mother_sleep_sem;
Mutex * wake_mutex;
Mutex * pots_mutex;
int available_pots;
int feedings_count;
int main(int argc, char * argv[]) {
    int m = atoi(argv[1]);
    int n = atoi(argv[2]);
    int t = atoi(argv[3]);
    if (m == 0) m = 10;
    if (n == 0) n = 10;
    if (t == 0) t = 10;
    cout << "There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << endl;
    cout << "Game starts!!!!!" << endl;
    pots_sem = new Semaphore("pots_sem", 0);
    mother_sleep_sem = new Semaphore("mother_sleep_sem", 0);
    wake_mutex = new Mutex("wake_mutex", 0);
    pots_mutex = new Mutex("pots_mutex", 0);
    feedings_count = 0;
    available_pots = 0;
    MotherEagle * mother = new MotherEagle(t, m);
    mother->Begin();
    BabyEagle * babies[n];
    for (int i = 1; i < n + 1; i ++) {
        babies[i] = new BabyEagle(i, t, mother);
        babies[i]->Begin();
    }
    mother->Join();
    delete mother;
    for (int i = 1; i < n; ++ i) {
        babies[i]->Join();
        delete babies[i];
    }
    delete pots_sem;
    delete mother_sleep_sem;
    delete wake_mutex;
    delete pots_mutex;
    cout << "Mother eagle retires after " << t << " feedings. Game ends!!!" << endl;
    return 0;
}
