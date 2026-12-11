#include <ThreadClass.h>
extern Semaphore * Queue;
extern Semaphore * Wake;
extern Semaphore * Ready;
extern Semaphore * Race;
extern int m;
extern int n;
extern int b;
extern int food;
extern bool retire;
class MotherEagle : public Thread {
    public: MotherEagle(int t);
    void goto_sleep(void);
    void food_ready(void);
    private: void ThreadFunc();
    char * buffer;
    int random;
    int feedings;
    int i;
    int j;
};
class BabyEagle : public Thread {
    public: BabyEagle(int n);
    void ready_to_eat(void);
    void finish_eating(void);
    private: void ThreadFunc();
    char * buffer;
    int random;
    int id;
    int i;
};
