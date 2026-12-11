#include "thread.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string>
Semaphore momSleep("momSleep", 0);
Semaphore doneEat("doneEat", 0);
Semaphore podLine("podLine", 1);
Semaphore podOpen("podOpen", 1);
Mutex writeMutex("writeMutex", 0);
Semaphore temp("temp", 0);
bool momWoken = false;
bool ext = false;
MotherEagle::MotherEagle(int pods, int bThreads, int feedCycles): m_pods(pods), m_babies(bThreads), m_cycles(feedCycles) {
}

void MotherEagle::ThreadFunc() {
    Thread::ThreadFunc();
    while (cycleIndex < m_cycles) {
        goto_sleep();
        if (cycleIndex != 0) {
            for (int i = 0; i<m_pods; i ++) {
                doneEat.Wait();
            }
        }
        for (int i = 0; i< rand() % 13; i ++) {
            Delay();
        }
        writeMutex.Lock();
        l = snprintf(m_buf, sizeof(m_buf), "Mother Eagle says \"Feeding (%d)\"\n", cycleIndex + 1);
        write(1, m_buf, l);
        writeMutex.Unlock();
        food_ready();
        cycleIndex ++;
        for (int i = 0; i< rand() % 13; i ++) {
            Delay();
        }
    }
    ext = true;
    for (int i = 0; i< m_babies - m_pods; i ++) {
        podLine.Signal();
    }
    for (int i = 0; i<m_babies; i ++) {
        doneEat.Wait();
    }
    writeMutex.Lock();
    l = snprintf(m_buf, sizeof(m_buf), "Mother Eagle retires after serving %d feedings. Game is over!!!\n", m_cycles);
    write(1, m_buf, l);
    Exit();
}

void MotherEagle::goto_sleep() {
    writeMutex.Lock();
    l = snprintf(m_buf, sizeof(m_buf), "Mother Eagle takes a nap\n");
    write(1, m_buf, l);
    writeMutex.Unlock();
    momSleep.Wait();
}

void MotherEagle::food_ready() {
    podCounter = m_pods;
    momWoken = false;
    for (int i = 0; i<m_pods; i ++) {
        podLine.Signal();
    }
    temp.Signal();
}

BabyEagle::BabyEagle(int threadNum): m_tNum(threadNum) {
}

void BabyEagle::printe(const char * format, ...) {
    writeMutex.Lock();
    va_list args;
    va_start(args, format);
    l = vsnprintf(m_buf, sizeof(m_buf), format, args);
    va_end(args);
    write(1, m_buf, l);
    writeMutex.Unlock();
}

void BabyEagle::ThreadFunc() {
    Thread::ThreadFunc();
    while (true) {
        Delay();
        ready_to_eat();
        for (int i = 0; i< rand() % 13; i ++) {
            Delay();
        }
        finish_eating();
    }
}

void BabyEagle::ready_to_eat() {
    podLine.Wait();
    podOpen.Wait();
    printe("%*cBaby Eagle %d is ready to eat\n", m_tNum, ' ', m_tNum);
    if (ext) {
        if (podCounter > 0) {
            printe("%*cBaby Eagle %d is eating using feeding pot %d.\n", m_tNum, ' ', m_tNum, podCounter);
            podCounter --;
            podOpen.Signal();
        } else {
            podOpen.Signal();
        }
    } else {
        if (podCounter > 0) {
            printe("%*cBaby Eagle %d is eating using feeding pot %d.\n", m_tNum, ' ', m_tNum, podCounter);
            podCounter --;
            podOpen.Signal();
        } else if (podCounter == 0) {
            if (! momWoken) {
                momWoken = true;
                printe("%*c Baby Eagle %d sees all feeding pots are empty and wakes up the Mother.\n", m_tNum, ' ', m_tNum);
                printe("Mother Eagle is awoke by Baby Eagle %d and starts preparing food.\n", m_tNum);
                momSleep.Signal();
                temp.Wait();
                printe("%*cBaby Eagle %d is eating using feeding pot %d.\n", m_tNum, ' ', m_tNum, podCounter);
                podCounter --;
                podOpen.Signal();
            } else {
                podOpen.Signal();
            }
        }
    }
}

void BabyEagle::finish_eating() {
    if (podCounter > 0) {
        printe("%*cBaby Eagle %d finishes eating\n", m_tNum, ' ', m_tNum);
    } else {
        printe("%*cBaby Eagle %d is done\n", m_tNum, ' ', m_tNum);
    }
    doneEat.Signal();
    if (ext) {
        Exit();
    }
}
