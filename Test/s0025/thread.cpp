#define _GNU_SOURCE
#include "thread.h"
#include <stdio.h>
#include <unistd.h>
#include <cstring>
#include <charconv>
#include <sys/uio.h>
static Semaphore meagleRest {
    "MotherEagleRest", 0
};
static Semaphore beagleCntDn {
    "BabyEagleCountDown", 1
};
static Semaphore potCntrLock {
    "PotLock", 1
};
extern Semaphore * eatingDone;
static int potsRemainingCntr {
    0
};
unsigned short BabyEagle::potCnt;
struct iovec * MotherEagle::wakerIOV;
bool BabyEagle::matured {
    false
};
void ready_to_eat(BabyEagle * caller) {
    writev(STDOUT_FILENO, std::initializer_list<struct iovec>{
        caller->indentBufIOV, BabyEagle::beagleBufIOV, caller->numBufIOV, BabyEagle::isIOV, BabyEagle::readyToIOV, BabyEagle::finishesEatIngIOVs[1], BabyEagle::endIOV
    }
    .begin(), 7);
    enterQueue: beagleCntDn.Wait();
    if (BabyEagle::matured) caller->Exit();
    potCntrLock.Wait();
    if (! potsRemainingCntr) {
        potCntrLock.Signal();
        for (unsigned short i = 1; i <= BabyEagle::potCnt; ++ i) eatingDone->Wait();
        writev(STDOUT_FILENO, std::initializer_list<struct iovec>{
            caller->indentBufIOV, BabyEagle::beagleBufIOV, caller->numBufIOV, BabyEagle::wakeMeagleIOVs[0], BabyEagle::feedingPotIOV[0], BabyEagle::finishesEatIngIOVs[2], BabyEagle::feedingPotIOV[1], BabyEagle::wakeMeagleIOVs[1], BabyEagle::endIOV
        }
        .begin(), 9);
        MotherEagle::wakerIOV = & caller->numBufIOV;
        meagleRest.Signal();
        goto enterQueue;
    } else {
        char potNoBuf[3] = {
            ' '
        };
        struct iovec potNoIOV = {
            potNoBuf, 0
        };
        auto res = std::to_chars(((char *) potNoIOV.iov_base) + 1,((char *) potNoIOV.iov_base) + 3, potsRemainingCntr);
        potNoIOV.iov_len = res.ptr -(char *) potNoIOV.iov_base;
        potsRemainingCntr --;
        writev(STDOUT_FILENO, std::initializer_list<struct iovec>{
            caller->indentBufIOV, BabyEagle::beagleBufIOV, caller->numBufIOV, BabyEagle::isIOV, BabyEagle::finishesEatIngIOVs[1], BabyEagle::finishesEatIngIOVs[2], BabyEagle::usingIOV, BabyEagle::finishesEatIngIOVs[2], BabyEagle::feedingPotIOV[0], BabyEagle::finishesEatIngIOVs[2], BabyEagle::feedingPotIOV[1], potNoIOV, BabyEagle::endIOV
        }
        .begin(), 13);
        potCntrLock.Signal();
    }
}

void finish_eating(struct iovec * indentIOV, struct iovec * numIOV) {
    eatingDone->Signal();
    writev(STDOUT_FILENO, std::initializer_list<struct iovec>{
        * indentIOV, BabyEagle::beagleBufIOV, * numIOV, BabyEagle::finishesEatIngIOVs[0], BabyEagle::finishesEatIngIOVs[1], BabyEagle::finishesEatIngIOVs[2], BabyEagle::endIOV
    }
    .begin(), 7);
}

void goto_sleep(void) {
    writev(STDOUT_FILENO, std::initializer_list<struct iovec>{
        MotherEagle::meagleIOV, MotherEagle::napIOV, BabyEagle::endIOV
    }
    .begin(), 3);
    meagleRest.Wait();
    writev(STDOUT_FILENO, std::initializer_list<struct iovec>{
        MotherEagle::meagleIOV, BabyEagle::isIOV, MotherEagle::wokeUpIOV[0], * MotherEagle::wakerIOV, MotherEagle::wokeUpIOV[1], BabyEagle::endIOV
    }
    .begin(), 6);
}

void food_ready(int feedingNo, int totalFeedings) {
    potsRemainingCntr = BabyEagle::potCnt;
    char * feedBuf;
    size_t len = asprintf(& feedBuf, "%d", feedingNo);
    writev(STDOUT_FILENO, std::initializer_list<struct iovec>{
        MotherEagle::meagleIOV, MotherEagle::sayFeedIOV[0], {
            feedBuf, len
        }, MotherEagle::sayFeedIOV[1]
    }
    .begin(), 4);
    free(feedBuf);
    for (unsigned short i = 1; i <= BabyEagle::potCnt +(feedingNo != totalFeedings); ++ i) beagleCntDn.Signal();
}

BabyEagle::BabyEagle(int tNo) : tNo(tNo) {
    auto && res = std::to_chars(numBufIntl + 1, numBufIntl + 3, tNo);
    numBufIOV.iov_len = res.ptr - numBufIntl;
    std::fill((char *) this->indentBufIOV.iov_base,(char *) this->indentBufIOV.iov_base + tNo, ' ');
    this->indentBufIOV.iov_len = tNo;
}

void BabyEagle::ThreadFunc(void) {
    Thread::ThreadFunc();
    writev(STDOUT_FILENO, std::initializer_list<struct iovec>{
        this->indentBufIOV, beagleBufIOV, this->numBufIOV, startIOV, endIOV
    }
    .begin(), 5);
    while (1) {
        unsigned char delays = rand() % 10;
        for (unsigned char i = 0; i <= delays; ++ i) Delay();
        ready_to_eat(this);
        delays = rand() % 10;
        for (unsigned char i = 0; i <= delays; ++ i) Delay();
        finish_eating(& this->indentBufIOV, & this->numBufIOV);
    }
}

MotherEagle::MotherEagle(unsigned int t, unsigned short n, BabyEagle * * bEagleList) : feedings(t), n(n), bEagleList(bEagleList) {
}

void MotherEagle::ThreadFunc(void) {
    Thread::ThreadFunc();
    writev(STDOUT_FILENO, std::initializer_list<struct iovec>{
        MotherEagle::meagleIOV, BabyEagle::startIOV, BabyEagle::endIOV
    }
    .begin(), 3);
    for (unsigned int f = 1; f <= feedings; ++ f) {
        goto_sleep();
        unsigned char delays = rand() % 10;
        for (unsigned char i = 0; i <= delays; ++ i) Delay();
        food_ready(f, feedings);
        delays = rand() % 10;
        for (unsigned char i = 0; i <= delays; ++ i) Delay();
    }
    for (unsigned short i = 0; i < BabyEagle::potCnt; ++ i) eatingDone->Wait();
    BabyEagle::matured = true;
    for (unsigned short i = 0; i < this->n; ++ i) beagleCntDn.Signal();
    for (unsigned short i = 0; i < this->n; ++ i)(this->bEagleList[i])->Join();
    std::cout << "Mother eagle retires after serving " << feedings << " feedings. Game is over!!!" << std::endl;
    Exit();
}
