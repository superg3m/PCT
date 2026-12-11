#include "thread.h"
#include <iostream>
#include <cstdlib>
int main(int argc, char * argv[]) {
    int m, n, t;
    if (argc == 4) {
        m = atoi(argv[1]) > 0 ? atoi(argv[1]) : 10;
        n = atoi(argv[2]) > 0 ? atoi(argv[2]) : 10;
        t = atoi(argv[3]) > 0 ? atoi(argv[3]) : 10;
    } else {
        std::cerr << "Usage: " << argv[0] << " <feeding pots> <baby eagles> <feedings>\n";
        return 1;
    }
    std::cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings.\n";
    std::cout << "MAIN: Game starts!!!!!\n";
    MotherEagle mother(t, m, n);
    BabyEagle * eagles[n];
    mother.Begin();
    for (int i = 0; i < n; ++ i) {
        eagles[i] = new BabyEagle(i + 1);
        eagles[i]->Begin();
    }
    mother.Join();
    return 0;
}
