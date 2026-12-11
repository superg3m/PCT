#include <iostream>
#include <ThreadClass.h>
extern int timesFed;
extern int awokenBy;
extern int * potArr;
extern int m;
extern int n;
extern int t;
class Baby : public Thread {
    public: Baby(int id): id(id) {
    }
    private: int id;
    void ThreadFunc();
};
class Mother : public Thread {
    public: Mother() {
    }
    private: void ThreadFunc();
};
