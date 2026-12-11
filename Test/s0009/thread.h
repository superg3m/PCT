#include <ThreadClass.h>
#include <iostream>
class BabyEagle : public Thread {
    public: BabyEagle(int childNum, int totalPots);
    private: int childNum;
    int totalPots;
    void ThreadFunc();
};
class MotherEagle : public Thread {
    public: MotherEagle(int feedings, int potFill);
    private: int feedings;
    int potFill;
    void ThreadFunc();
};
