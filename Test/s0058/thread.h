#include <ThreadClass.h>
#include <iostream>
#include <vector>
class thread : public Thread {
    public: thread(int i, int p, int f);
    private: int name;
    int feedingPots;
    int feedings;
    void ThreadFunc();
};
