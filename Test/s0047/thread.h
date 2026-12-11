#include <ThreadClass.h>
extern int * bowls;
extern int bowlCount;
extern int feedingsToExecute;
extern int eaglesWaiting;
extern int eagleCount;
extern Semaphore * eaglesDone;
class eagle : public Thread {
    public: eagle(int num);
    private: void ThreadFunc();
    int eagleNum;
};
class mother : public Thread {
    public: mother();
    private: void ThreadFunc();
};
