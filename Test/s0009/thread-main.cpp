#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>
#include <cstring>
#include "thread.h"
#include <ThreadClass.h>
int main(int argc, char * argv[]) {
    if (argc < 4) {
        char * errOut = "Not enough arguments.\n";
        write(1, errOut, strlen(errOut));
        return - 1;
    }
    int feedingPots = atoi(argv[1]);
    if (feedingPots == 0) {
        feedingPots = 10;
    }
    int babyEagles = atoi(argv[2]);
    if (babyEagles == 0) {
        babyEagles = 10;
    }
    int feedings = atoi(argv[3]);
    if (feedings == 0) {
        feedings = 10;
    }
    char buffer[256];
    sprintf(buffer, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", babyEagles, feedingPots, feedings);
    write(1, buffer, strlen(buffer));
    char * out = "MAIN: Game Start!!!\n";
    write(1, out, strlen(out));
    MotherEagle * mother;
    mother = new MotherEagle(feedings, feedingPots);
    mother->Begin();
    BabyEagle * babies[babyEagles];
    for (int i = 0; i < babyEagles; i ++) {
        babies[i] = new BabyEagle(i + 1, feedingPots);
        babies[i]->Begin();
    }
    mother->Join();
    return 0;
}
