#include "thread.h"
#include <cstdlib>
#include <cstring>
int main(int argc, char * argv[]) {
    char printBuf[256];
    int len;
    if (argc != 4) {
        len = snprintf(printBuf, sizeof(printBuf), "Usage: ./prog4 <m pots> <n baby eagles> <t feeding cycles>\n");
        write(1, printBuf, len);
        return 1;
    }
    int numPots = atoi(argv[1]);
    int numBabyEagles = atoi(argv[2]);
    int numFeedings = atoi(argv[3]);
    numPots =(numPots > 0) ? numPots : 10;
    numBabyEagles =(numBabyEagles > 0) ? numBabyEagles : 10;
    numFeedings =(numFeedings > 0) ? numFeedings : 10;
    if (numPots > 0 && numPots <= numBabyEagles && numBabyEagles <= 20 && numFeedings > 0) {
        len = snprintf(printBuf, sizeof(printBuf), "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\nMAIN: Game starts!!!!!\n", numBabyEagles, numPots, numFeedings);
        write(1, printBuf, len);
        MotherEagle mother(numFeedings, numPots);
        mother.Begin();
        BabyEagle * babyEagles[numBabyEagles];
        for (int i = 0; i < numBabyEagles; ++ i) {
            babyEagles[i] = new BabyEagle(i + 1);
            babyEagles[i]->Begin();
        }
        mother.Join();
    } else {
        len = snprintf(printBuf, sizeof(printBuf), "Error: Arguments must satisfy 0 < m <= n <= 20 and t > 0\n");
        write(1, printBuf, len);
        return 1;
    }
    return 0;
}
