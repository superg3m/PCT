#include "thread.h"
#include <iostream>
using namespace std;
int m, t, n, feedingsLeft, potsFilled;
int emptyPots = 0;
bool retired = false;
bool motherAwake = false;
Semaphore motherSleep("MotherSleep", 0);
Semaphore potsAvailable("PotsAvailable", 0);
Semaphore potsRefilled("PotsRefilled", 0);
Semaphore * feedingPots;
Mutex potMutex("PotMutex");
Mutex motherWakeMutex("MotherWakeMutex");
Mutex printMutex("PrintMutex");
int main(int argc, char * argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " m n t" << std::endl;
        return 1;
    }
    m = std::stoi(argv[1]);
    n = std::stoi(argv[2]);
    t = std::stoi(argv[3]);
    if (m <= 0 || n <= 0 || t <= 0 || m > n) {
        std::cerr << "Invalid arguments. Ensure 0 < m <= n and t > 0." << std::endl;
        return 1;
    }
    feedingsLeft = t;
    potsFilled = 0;
    feedingPots = new Semaphore("FeedingPots", m);
    MotherEagle mother;
    mother.Begin();
    BabyEagle * babyEagles[n];
    for (int i = 0; i < n; ++ i) {
        babyEagles[i] = new BabyEagle(i + 1);
        babyEagles[i]->Begin();
    }
    mother.Join();
    for (int i = 0; i < n; ++ i) {
        babyEagles[i]->Join();
        delete babyEagles[i];
    }
    delete feedingPots;
    return 0;
}
