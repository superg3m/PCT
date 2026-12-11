#ifndef PROG4THD_H
#define PROG4THD_H
#include <ThreadClass.h>
#include <sys/uio.h>
class MotherEagle;
class BabyEagle : public Thread {
    public: BabyEagle(int tNo);
    static constexpr struct iovec isIOV = {
        (char *) " is ", 4
    };
    static constexpr struct iovec usingIOV = {
        (char *) " us", 3
    };
    static constexpr struct iovec readyToIOV = {
        (char *) "ready to ", 9
    };
    static constexpr struct iovec feedingPotIOV[] = {
        {
            (char *) " feed", 5
        }, {
            (char *) " pot", 4
        }
    };
    static constexpr struct iovec wakeMeagleIOVs[] = {
        {
            (char *) " sees all", 9
        }, {
            (char *) "s are empty and wakes up the mother", 35
        }
    };
    static constexpr struct iovec beagleBufIOV = {
        (char *) "Baby eagle", 10
    };
    static constexpr struct iovec finishesEatIngIOVs[] = {
        {
            (char *) " finishes ", 10
        }, {
            (char *) "eat", 3
        }, {
            (char *) "ing", 3
        }
    };
    static constexpr struct iovec endIOV = {
        (char *) ".\n", 2
    };
    static constexpr struct iovec startIOV = {
        (char *) " started", 8
    };
    static unsigned short potCnt;
    static bool matured;
    struct iovec indentBufIOV = {
        (char[20]) {
        }, 0
    };
    struct iovec numBufIOV = {
        numBufIntl, 0
    };
    private: const int tNo;
    char numBufIntl[3] = {
        ' '
    };
    void ThreadFunc();
};
class MotherEagle : public Thread {
    public: MotherEagle(unsigned int t, unsigned short n, BabyEagle * * bEagleList);
    static struct iovec * wakerIOV;
    static constexpr struct iovec wokeUpIOV[] = {
        {
            (char *) "awoke by baby eagle", 19
        }, {
            (char *) " and starts preparing food", 26
        }
    };
    static constexpr struct iovec sayFeedIOV[] = {
        {
            (char *) " says \"Feeding (", 16
        }, {
            (char *) ")\"\n", 3
        }
    };
    static constexpr struct iovec meagleIOV = {
        (char *) "Mother eagle", 12
    };
    static constexpr struct iovec napIOV = {
        (char *) " takes a nap", 12
    };
    private: unsigned int feedings;
    const unsigned short n;
    BabyEagle * * bEagleList;
    void ThreadFunc();
};
#endif
