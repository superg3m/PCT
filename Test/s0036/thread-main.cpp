#include <iostream>
#include <cstdlib>
#include "thread.h"
int main(int argc, char * argv[]) {
    int m = 10, n = 10, t = 10;
    if (argc == 4) {
        m = atoi(argv[1]) > 0 ? atoi(argv[1]) : 10;
        n = atoi(argv[2]) > 0 ? atoi(argv[2]) : 10;
        t = atoi(argv[3]) > 0 ? atoi(argv[3]) : 10;
    }
    if (m <= 0 || n <= 0 || t <= 0 || m > n || n > 20) {
        std::cerr << "Invalid input values. Ensure 0 < m <= n <= 20 and t > 0.\n";
        return 1;
    }
    available_pots = m;
    feedings_remaining = t;
    std::cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings.\n";
    std::cout << "MAIN: Game starts!!!!!\n";
    MotherEagle mother(t);
    mother.Begin();
    BabyEagle * eagles[n];
    for (int i = 0; i < n; i ++) {
        eagles[i] = new BabyEagle(i + 1);
        eagles[i]->Begin();
    }
    mother.Join();
    for (int i = 0; i < n; i ++) {
        eagles[i]->Join();
        delete eagles[i];
    }
    std::cout << "Mother eagle retires after serving " << t << " feedings. Game is over!!!\n";
    return 0;
}
