#include <iostream>
#include <ThreadClass.h>
class BabyEagleThread : public Thread {
    public: BabyEagleThread(int eaglenum, int * potVector, int m, int t);
    private: void ThreadFunc();
    int eagleNum;
    int * potVector;
    int t;
    int m;
};
class MotherEagleThread : public Thread {
    public: MotherEagleThread(int t, int * potVector, int m, int n);
    private: void ThreadFunc();
    int t;
    int m;
    int n;
    int * potVector;
    int counter;
};
int ready_to_eat(int potVector[], int threadNum, int m, int t);
void finish_eating(int threadNum, int t);
int goto_sleep();
void food_ready(int potVector[], int m, int n, int t);
int random_delay();
