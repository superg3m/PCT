#include "thread.h"
Semaphore * Waiting;
Semaphore * ReceivePot;
Semaphore * WakeMother;
Semaphore * FinishedHunting;
Semaphore * BabysEating;
Semaphore * MotherHunting;
int momHunting = 0;
int filledPots = 0;
int main(int argc, char * argv[]) {
    const int DEFUALT = 10;
    int feedingPots =(atoi(argv[1]) == 0) ? DEFUALT : atoi(argv[1]);
    int babyCount =(atoi(argv[2]) == 0) ? DEFUALT : atoi(argv[2]);
    int feedings =(atoi(argv[3]) == 0) ? DEFUALT : atoi(argv[3]);
    cout << "MAIN: There are " << babyCount << " baby eagles, " << feedingPots << " feeding pots, and " << feedings << " feedings." << endl;
    cout << "MAIN: Game starts!!!!!" << endl;
    Waiting = new Semaphore("", 1);
    ReceivePot = new Semaphore("", 1);
    WakeMother = new Semaphore("", 0);
    BabysEating = new Semaphore("", feedingPots);
    FinishedHunting = new Semaphore("", 0);
    MotherHunting = new Semaphore("", 1);
    Mother * motherE;
    motherE = new Mother(feedings, feedingPots);
    motherE->Begin();
    Baby * babyE[babyCount];
    for (int i = 0; i<babyCount; i ++) {
        babyE[i] = new Baby(i + 1);
        babyE[i]->Begin();
    }
    motherE->Join();
    return 0;
}
