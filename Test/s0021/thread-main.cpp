#include "thread.h"
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <cstdlib>
int main(int argc, char * argv[]) {
    int n = std::atoi(argv[1]);
    int m = std::atoi(argv[2]);
    int t = std::atoi(argv[3]);
    if (n == 0) {
        n = 10;
    } else if (m == 0) {
        m = 10;
    } else if (t == 0) {
        t = 10;
    }
    std::cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings.\n";
    std::cout << "MAIN: Game starts!!!!!\n";
    MotherEagle mother(m, t);
    std::vector<BabyEagle *> babies;
    for (int i = 1; i <= n; ++ i) {
        babies.push_back(new BabyEagle(i, & mother));
        std::this_thread::sleep_for(std::chrono::seconds(rand() % 5 + 1));
    }
    for (auto & baby : babies) {
        if (baby->thread.joinable()) baby->thread.join();
    }
    std::cout << "Print Statment\n";
    mother.retire();
    for (auto & baby : babies) {
        delete baby;
    }
    return 0;
}
