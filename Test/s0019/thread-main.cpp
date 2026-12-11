#include <iostream>
#include "thread.h"
int main(int argc, char * * argv) {
    int num_babies = atoi(argv[1]);
    if (num_babies == 0) {
        num_babies = 10;
    }
    int feeding_pots = atoi(argv[2]);
    if (feeding_pots == 0) {
        feeding_pots = 10;
    }
    int feedings = atoi(argv[3]);
    if (feedings == 0) {
        feedings = 10;
    }
    cout << "MAIN: There are " << num_babies << " baby eagles, " << feeding_pots << " feeding pots, and " << feedings << " feedings." << endl;
    cout << "MAIN: Game starts!!!!!" << endl;
    srand48(100 *(getpid() + 100));
    int full_avail_pots = 0;
    int curr_eating = 0;
    int awoken_by = 0;
    Semaphore * food_avail = new Semaphore("food_avail", 0);
    Mutex * check_pots = new Mutex("check_pots");
    Semaphore * mother_done = new Semaphore("mother_done", 0);
    Semaphore * wake_mother = new Semaphore("wake_mother", 0);
    Semaphore * mother_left = new Semaphore("mother_left", 0);
    int babies_exited = 0;
    MotherThread * mother = new MotherThread(& awoken_by, & full_avail_pots, feeding_pots, feedings, wake_mother, mother_done, mother_left);
    mother->Begin();
    BabyThread * * baby = new BabyThread *[num_babies];
    for (int i = 1; i <= num_babies; i ++) {
        baby[i - 1] = new BabyThread(i, num_babies, food_avail, & full_avail_pots, & curr_eating, & awoken_by, check_pots, mother_done, wake_mother, & babies_exited, mother_left);
        baby[i - 1]->Begin();
    }
    for (int i = 0; i < num_babies; i ++) {
        baby[i]->Join();
    }
    mother->Join();
    delete(baby);
    Exit();
    return 0;
}
