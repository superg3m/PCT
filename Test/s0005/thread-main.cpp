#include "thread.h"
#include <stdarg.h>
#include <ThreadClass.h>
#define BUFF_SIZE 1024
int m, n, t;
int * pots;
void custom_print(int n, const char * print_format, ...) {
    char buffer[BUFF_SIZE];
    va_list args;
    va_start(args, print_format);
    std::string spaces(n, ' ');
    int adjusted_format = vsnprintf(buffer, BUFF_SIZE - n, print_format, args);
    va_end(args);
    std::string print_output = spaces + std::string(buffer, adjusted_format);
    write(STDOUT_FILENO, print_output.c_str(), print_output.size());
}

int main(int argc, char * argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <num_pots> <num_baby_eagles> <feedings_per_eagle>" << std::endl;
        return 1;
    }
    m = atoi(argv[1]);
    n = atoi(argv[2]);
    t = atoi(argv[3]);
    std::cout << "MAIN: There are " << n << " baby eagles, " << m << " feeding pots, and " << t << " feedings." << std::endl;
    std::cout << "MAIN: Game starts!!!!!" << std::endl;
    pots =(int *) malloc(m * sizeof(int));
    for (int i = 0; i < m; i ++) {
        pots[i] = 0;
    }
    MotherEagle mother(m, t);
    mother.Begin();
    BabyEagle * baby_eagles[n];
    for (int i = 0; i < n; i ++) {
        baby_eagles[i] = new BabyEagle(i + 1, & mother, - 5);
        baby_eagles[i]->Begin();
    }
    mother.Join();
    for (int i = 0; i < n; i ++) {
        baby_eagles[i]->Join();
        delete baby_eagles[i];
    }
    custom_print(0, "Mother eagle retires after serving %d feedings. Game ends!!!\n", t);
    free(pots);
    return 0;
}
