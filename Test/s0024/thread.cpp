#include <ThreadClass.h>
#include "thread.h"
#include <fstream>
#include <cstring>
Semaphore * wakeup = new Semaphore("Wakeup", 0);
Semaphore * eating = new Semaphore("Eating", 0);
Mutex * lock = new Mutex("Lock it up");
Baby::Baby(int i, int m, int t, int * waker, int * feedcount, int * pot, int * potFinished) :i(i), m(m), t(t), waker(waker), feedcount(feedcount), pot(pot), potFinished(potFinished) {
    ThreadName.seekp(0, ios::beg);
    ThreadName << "Sorting" << '(' << i << ':' << m << ')' << '\0';
}

void Baby::ThreadFunc() {
    Thread::ThreadFunc();
    char msg[100];
    char length = 0;
    for (int k = 0; k < i + 1; k ++) {
        length += sprintf(msg + length, " ");
    }
    sprintf(msg + length, "Baby eagle %d started.\n", i + 1);
    write(1, msg, strlen(msg));
    while (1 == 1) {
        Delay();
        ready_to_eat(m, potFinished, waker, pot, i);
        Delay();
        finish_eating(potFinished, feedcount, t, i);
    }
}

void Baby::ready_to_eat(int m, int * potFinished, int * waker, int * pot, int i) {
    char msg[100];
    char length = 0;
    for (int k = 0; k < i + 1; k ++) {
        length += sprintf(msg + length, " ");
    }
    sprintf(msg + length, "Baby eagle %d is ready to eat.\n", i + 1);
    write(1, msg, strlen(msg));
    lock->Lock();
    if (* waker == - 1 && * potFinished == m) {
        char text[100];
        char length1 = 0;
        for (int k = 0; k < i + 1; k ++) {
            length1 += sprintf(text + length1, " ");
        }
        sprintf(text + length1, "Baby eagle %d sees all feeding pots are empty and wakes up the mother. \n", i + 1);
        write(1, text, strlen(text));
        * waker = i + 1;
        wakeup->Signal();
    }
    lock->Unlock();
    eating->Wait();
    lock->Lock();
    if (* pot == 0) {
        lock->Unlock();
        Exit();
    }
    char out[100];
    char length2 = 0;
    for (int k = 0; k < i + 1; k ++) {
        length2 += sprintf(out + length2, " ");
    }
    sprintf(out + length2, "Baby eagle %d is eating and using feeding pot %d. \n", i + 1, * pot);
    write(1, out, strlen(out));
    (* pot) --;
    lock->Unlock();
}

void Baby::finish_eating(int * potFinished, int * feedcount, int t, int i) {
    char msg[100];
    char length = 0;
    for (int k = 0; k < i + 1; k ++) {
        length += sprintf(msg + length, " ");
    }
    sprintf(msg + length, "Baby eagle %d finishes eating.\n", i + 1);
    write(1, msg, strlen(msg));
    lock->Lock();
    (* potFinished) ++;
    if (* feedcount == t) {
        lock->Unlock();
        Exit();
    }
    lock->Unlock();
}

Mother::Mother(int m, int t, int n, int * feedcount, int * waker, int * pot, int * potFinished) :m(m), t(t), n(n), feedcount(feedcount), waker(waker), pot(pot), potFinished(potFinished) {
    ThreadName.seekp(0, ios::beg);
    ThreadName << "Sorting" << '(' << m << ':' << t << ')' << '\0';
}

void Mother::ThreadFunc() {
    Thread::ThreadFunc();
    char msg[100];
    sprintf(msg, "Mother eagle started. \n");
    write(1, msg, strlen(msg));
    while (* feedcount < t) {
        goto_sleep(waker);
        Delay();
        food_ready(waker, feedcount, m, pot, potFinished);
        Delay();
    }
    for (int i = 0; i <= n; i ++) {
        eating->Signal();
    } while (1 == 1) {
        lock->Lock();
        if (* potFinished == m) {
            break;
        }
        lock->Unlock();
    }
    lock->Unlock();
    sprintf(msg, "Mother eagle reitres after serving %d feedings. Game ends!!!\n", * feedcount);
    write(1, msg, strlen(msg));
    Exit();
}

void Mother::goto_sleep(int * waker) {
    char msg[100];
    sprintf(msg, "Mother eagle takes a nap. \n");
    write(1, msg, strlen(msg));
    wakeup->Wait();
    sprintf(msg, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", * waker);
    write(1, msg, strlen(msg));
}

void Mother::food_ready(int * waker, int * feedcount, int m, int * pot, int * potFinished) {
    lock->Lock();
    int x = * feedcount + 1;
    * feedcount = x;
    * pot = m;
    * potFinished = 0;
    * waker = - 1;
    lock->Unlock();
    char msg[100];
    sprintf(msg, "Mother eagle says \"Feeding (%d)\" \n", * feedcount);
    write(1, msg, strlen(msg));
    for (int i = 0; i < m; i ++) {
        eating->Signal();
    }
}
