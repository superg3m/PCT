#include "thread.h"
int main(int argc, char * argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: ./prog4 <m> <n> <t>\n";
        return 1;
    }
    m = std::max(1, atoi(argv[1]));
    n = std::max(1, atoi(argv[2]));
    t = std::max(1, atoi(argv[3]));
    MotherEagle * mother = new MotherEagle();
    BabyEagle * baby_threads[n];
    for (int i = 0; i < n; ++ i) {
        baby_threads[i] = new BabyEagle(i + 1);
    }
    mother->Begin();
    for (int i = 0; i < n; ++ i) {
        baby_threads[i]->Begin();
    }
    mother->Join();
    for (int i = 0; i < n; ++ i) {
        baby_threads[i]->Join();
        delete baby_threads[i];
    }
    delete mother;
    return 0;
}
