#include "thread.h"
#include <iostream>
#include <string>
int main(int argc, char * argv[]) {
    int m = 10;
    int n = 10;
    int t = 10;
    if (argc == 4) {
        m = atoi(argv[1]) > 0 ? atoi(argv[1]) : 10;
        n = atoi(argv[2]) > 0 ? atoi(argv[2]) : 10;
        t = atoi(argv[3]) > 0 ? atoi(argv[3]) : 10;
    }
    if (m > n) m = n;
    if (n > 20) n = 20;
    std::cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << std::endl;
    std::cout << "MAIN: Game starts!!!!!" << std::endl;
    ThreadGlobals::numPots = m;
    ThreadGlobals::feedingPots = new Semaphore *[m];
    for (int i = 0; i < m; i ++) {
        std::string name = "pot" + std::to_string(i);
        ThreadGlobals::feedingPots[i] = new Semaphore(name.c_str(), 1);
    }
    ThreadGlobals::potStatus = new bool[m];
    for (int i = 0; i < m; i ++) {
        ThreadGlobals::potStatus[i] = false;
    }
    MotherEagle * mother = new MotherEagle(m, t);
    BabyEagle * * babies = new BabyEagle *[n];
    mother->Begin();
    for (int i = 0; i < n; i ++) {
        babies[i] = new BabyEagle(i + 1, m, t);
        babies[i]->Begin();
    }
    mother->Join();
    for (int i = 0; i < n; i ++) {
        babies[i]->Join();
        delete babies[i];
    }
    delete[] babies;
    delete mother;
    for (int i = 0; i < m; i ++) {
        delete ThreadGlobals::feedingPots[i];
    }
    delete[] ThreadGlobals::feedingPots;
    delete[] ThreadGlobals::potStatus;
    return 0;
}
