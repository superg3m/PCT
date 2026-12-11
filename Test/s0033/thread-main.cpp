#include "thread.h"
int main(int argc, char * * argv) {
    int m, n, t;
    m = atoi(argv[1]);
    n = atoi(argv[2]);
    t = atoi(argv[3]);
    srand(time(NULL));
    m = m ? m : 10;
    n = n ? n : 10;
    t = t ? t : 10;
    cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << endl;
    bool * pots = new bool[m];
    for (int i = 0; i < m; i ++) pots[i] = false;
    Semaphore in_pots = Semaphore("in_pots", m);
    BabyEagleThread * * baby_threads = new BabyEagleThread *[n];
    for (int i = 0; i < n; i ++) baby_threads[i] = new BabyEagleThread(& in_pots, pots, i + 1, m);
    MotherEagleThread * mother_thread = new MotherEagleThread(baby_threads, & in_pots, pots, n, m, t);
    cout << "MAIN: Game starts!!!!!" << endl;
    mother_thread->Begin();
    for (int i = 0; i < n; i ++) baby_threads[i]->Begin();
    mother_thread->Join();
    cout << "Mother eagle retires after serving " << t << " feedings. Game ends!!!" << endl;
    delete mother_thread;
    for (int i = 0; i < n; i ++) delete baby_threads[i];
    delete[] baby_threads;
    delete[] pots;
    Exit();
    return 0;
}
