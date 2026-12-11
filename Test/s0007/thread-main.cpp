#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <ThreadClass.h>
#include <iostream>
#include "thread.h"
using namespace std;
int timesFed = 0;
int awokenBy;
int * potArr;
int m;
int n;
int t;
int main(int argc, char * argv[]) {
    if (argc < 3) {
        printf("Too few Args!\n");
        exit(1);
    }
    m = atoi(argv[1]) != 0 ? atoi(argv[1]) : 10;
    n = atoi(argv[2]) != 0 ? atoi(argv[2]) : 10;
    t = atoi(argv[3]) != 0 ? atoi(argv[3]) : 10;
    char buffer[1024];
    sprintf(buffer, "MAIN: There are %d baby eagles, %d feeding pots, and %d feedings.\n", n, m, t);
    write(1, buffer, strlen(buffer));
    potArr = new int[m];
    for (int i = 0; i <m; i ++) {
        potArr[i] = 2;
    }
    Baby * * threads = new Baby *[n];
    sprintf(buffer, "MAIN: Game starts!!!!!\n");
    write(1, buffer, strlen(buffer));
    Mother mother;
    mother.Begin();
    for (int i = 0; i < n; i ++) {
        threads[i] = new Baby(i);
        threads[i]->Begin();
    }
    mother.Join();
    free(threads);
    free(potArr);
}
