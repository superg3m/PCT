#ifndef THREAD
#define THREAD
#include <ThreadClass.h>
#include <math.h>
#include <string.h>
extern Semaphore * Waiting;
extern Semaphore * ReceivePot;
extern Semaphore * WakeMother;
extern Semaphore * FinishedHunting;
extern Semaphore * BabysEating;
extern Semaphore * MotherHunting;
extern int filledPots;
extern int momWentToGetMilkAndNeverCameHome;
class Mother : public Thread {
    public: Mother(int feed, int pots) {
        feedings = feed;
        potCount = pots;
    }
    void goto_sleep() {
        for (int i = 0; i<potCount; i ++) {
            BabysEating->Wait();
        }
        sprintf(buf, "Mother eagle takes a nap.\n");
        write(1, buf, strlen(buf));
        WakeMother->Wait();
    }
    void food_ready() {
        filledPots = potCount;
        FinishedHunting->Signal();
        for (int i = 0; i<potCount; i ++) {
            Waiting->Signal();
        }
    }
    private: int feedings;
    int potCount;
    char buf[100];
    void ThreadFunc();
};
class Baby : public Thread {
    public: Baby(int i) {
        babyID = i;
    }
    void ready_to_eat() {
        check_to_see_if_mom_left_to_get_milk_and_never_came_back_home();
        sprintf(buf, "%*cBaby eagle %d is ready to eat\n", babyID, spc, babyID);
        write(1, buf, strlen(buf));
        Waiting->Wait();
        ReceivePot->Wait();
        if (filledPots == 0) {
            MotherHunting->Wait();
            if (filledPots == 0) {
                check_to_see_if_mom_left_to_get_milk_and_never_came_back_home();
                sprintf(buf, "%*cBaby eagle %d sees all feeding pots are empty and wakes up the mother.\n", babyID, spc, babyID);
                write(1, buf, strlen(buf));
                sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", babyID);
                WakeMother->Signal();
                FinishedHunting->Wait();
                write(1, buf, strlen(buf));
            }
            MotherHunting->Signal();
        }
        if (filledPots > 0) {
            sprintf(buf, "%*cBaby eagle %d is eating using feeding pot %d\n", babyID, spc, babyID, filledPots --);
            write(1, buf, strlen(buf));
            ReceivePot->Signal();
            Waiting->Signal();
        }
    }
    void finish_eating() {
        sprintf(buf, "%*cBaby eagle %d finishes eating.\n", babyID, spc, babyID);
        write(1, buf, strlen(buf));
        BabysEating->Signal();
    }
    void check_to_see_if_mom_left_to_get_milk_and_never_came_back_home() {
        if (filledPots == 0 && momWentToGetMilkAndNeverCameHome) {
            ReceivePot->Signal();
            Waiting->Signal();
            MotherHunting->Signal();
            Exit();
        }
    }
    private: char buf[100];
    int babyID;
    const static char spc = ' ';
    void ThreadFunc();
};
#endif
