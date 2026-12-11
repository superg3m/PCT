#include "thread.h"
int main(int argc, char * * argv) {
    if (argc < 4) {
        writef("FAULT: Invalid number of arguemnts");
        exit(- 1);
    }
    int num_Eagles = atoi(argv[2]);
    int num_Bowls = atoi(argv[1]);
    int num_Retire = atoi(argv[3]);
    if (num_Eagles <= 0 || num_Eagles > 20) {
        num_Eagles = 10;
    }
    if (num_Bowls <= 0 || num_Bowls > 20) {
        num_Bowls = 10;
    }
    if (num_Retire <= 0) {
        num_Retire = 10;
    }
    writef("MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\nMAIN: Game starts!!!!!\n", num_Eagles, num_Bowls, num_Retire);
    BabyEagle * be[20];
    MomEagle * mom = new MomEagle(num_Bowls, num_Retire, num_Eagles);
    mom->Begin();
    for (int i = 0; i < num_Eagles; i ++) {
        be[i] = new BabyEagle(i);
        be[i]->Begin();
    }
    mom->Join();
}
