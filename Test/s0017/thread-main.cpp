#include "thread.h"
#include <iostream>
#include <vector>
int main(int argc, char * argv[]) {
    if (argc != 4) {
        std::cerr << "Error: wrong number of arguments\n";
        return 1;
    }
    int m =(argc > 1) ? atoi(argv[1]) : 10;
    int n =(argc > 2) ? atoi(argv[2]) : 10;
    int t =(argc > 3) ? atoi(argv[3]) : 10;
    std::cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << std::endl;
    std::cout << "MAIN: Game starts!!!!!" << std::endl;
    MotherEagle mother(m, t);
    mother.Begin();
    std::vector<BabyEagle *> baby_eagles;
    for (int i = 0; i < n; ++ i) {
        baby_eagles.push_back(new BabyEagle(i + 1, & mother));
        baby_eagles.back()->Begin();
    }
    for (auto & eagle : baby_eagles) {
        eagle->Join();
    }
    mother.Join();
    std::cout << "Mother eagle retires after serving all feedings. Game is over!!!\n";
    return 0;
}
