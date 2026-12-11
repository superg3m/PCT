#include "thread.h"
#include <sys/uio.h>
#include <stdlib.h>
Semaphore * eatingDone;
int main(int argc, char * * argv) {
    BabyEagle::potCnt =(argv[1][0] == '0' && argv[1][1] == 0) ? 10 : atoi(argv[1]);
    unsigned short beagleCnt =(argv[2][0] == '0' && argv[2][1] == 0) ? 10 : atoi(argv[2]);
    unsigned int feedings =(argv[3][0] == '0' && argv[3][1] == 0) ? 10 : atoi(argv[3]);
    std::cout << "MAIN: There are " << beagleCnt << " baby eagles, " << BabyEagle::potCnt << " feeding pots, and " << feedings << " feedings.\n" "MAIN: Game starts!!!!!" << std::endl;
    auto && eatingDoneReal = Semaphore("EatingDone", BabyEagle::potCnt);
    eatingDone = & eatingDoneReal;
    srand(time(NULL));
    BabyEagle * bEagles[beagleCnt];
    for (int i = 0; i < beagleCnt; ++ i) {
        bEagles[i] = new BabyEagle(i + 1);
        bEagles[i]->Begin();
    }
    MotherEagle mEagle = {
        feedings, beagleCnt, bEagles
    };
    mEagle.Begin();
    mEagle.Join();
    for (int i = 0; i < beagleCnt; ++ i) delete bEagles[i];
    return 0;
}
