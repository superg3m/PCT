#include <stdlib.h>
#include "thread.h"
int main(int argc, char * argv[]) {
    if (argc < 4) {
        return 1;
    }
    int pot_count = atoi(argv[1]);
    if (pot_count <= 0) {
        pot_count = 10;
    }
    int baby_count = atoi(argv[2]);
    if (baby_count <= 0) {
        baby_count = 10;
    }
    int feedings = atoi(argv[3]);
    if (feedings <= 0) {
        feedings = 10;
    }
    Semaphore * potsems[pot_count];
    int * pots =(int *) malloc(sizeof(int) * pot_count);
    for (int i = 0; i < pot_count; i ++) {
        potsems[i] = new Semaphore("1", 1);
        pots[i] = 0;
    }
    Semaphore * mutex = new Semaphore("2", 1);
    Semaphore * baby_go = new Semaphore("3", 0);
    Semaphore * mother_go = new Semaphore("4", 0);
    Semaphore * iom = new Semaphore("5", 1);
    int baby_id = 0;
    cout << "MAIN: There are " << baby_count << " baby eagles, " << pot_count << " feeding pots and " << feedings << " feedings.\nMAIN: Game starts!!\n";
    Mother * mother = new Mother(feedings, pot_count, pots,(Semaphore * *) potsems, mutex, baby_go, mother_go, & baby_id, iom);
    mother->Begin();
    Baby * babies[baby_count];
    for (int i = 0; i < baby_count; i ++) {
        babies[i] = new Baby(i + 1, pot_count, pots,(Semaphore * *) potsems, mutex, baby_go, mother_go, & baby_id, iom);
        babies[i]->Begin();
    }
    mother->Join();
    free(pots);
    return 0;
}
