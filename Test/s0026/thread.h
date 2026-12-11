#include <ThreadClass.h>
#include <cstring>
#include <cstdio>
#include <cmath>
class BabyEagle:public Thread {
    public: BabyEagle(int num);
    private: int eagleNum;
    void ThreadFunc();
};
class MotherEagle:public Thread {
    public: MotherEagle(int t);
    private: int feedingCycles;
    int feeding;
    void ThreadFunc();
};
