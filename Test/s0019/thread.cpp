#include "thread.h"
MotherThread::MotherThread(int * awoken_by, int * full_avail_pots, int num_pots, int feedings, Semaphore * wake_mother, Semaphore * mother_done, Semaphore * mother_left) :awoken_by(awoken_by), full_avail_pots(full_avail_pots), feedings(feedings), num_pots(num_pots), wake_mother(wake_mother), mother_done(mother_done), mother_left(mother_left) {
}

BabyThread::BabyThread(int baby_num, int num_babies, Semaphore * food_avail, int * full_avail_pots, int * curr_eating, int * awoken_by, Mutex * check_pots, Semaphore * mother_done, Semaphore * wake_mother, int * babies_exited, Semaphore * mother_left) :baby_num(baby_num), num_babies(num_babies), food_avail(food_avail), full_avail_pots(full_avail_pots), curr_eating(curr_eating), awoken_by(awoken_by), check_pots(check_pots), mother_done(mother_done), wake_mother(wake_mother), babies_exited(babies_exited), mother_left(mother_left) {
}

void goto_sleep(Semaphore * wake_mother) {
    char buf[128] = {
        0
    };
    int buf_len = sprintf(buf, "Mother eagle takes a nap.\n");
    write(1, buf, buf_len);
    wake_mother->Wait();
}

void food_ready(int * full_avail_pots, int num_pots, Semaphore * mother_done, int * awoken_by, int last, Semaphore * mother_left, int feedings) {
    * full_avail_pots = num_pots;
    mother_done->Signal();
    if (last == 0) {
        * awoken_by = - 1;
        mother_left->Wait();
        char buf[128] = {
            0
        };
        int buf_len = sprintf(buf, "Mother eagles retires after serving %d feedings. Game is over!!!\n", feedings);
        write(1, buf, buf_len);
    }
}

void MotherThread::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[256] = {
        0
    };
    int buf_len = sprintf(buf, "Mother eagle started.\n");
    write(1, buf, buf_len);
    * awoken_by = 0;
    int delay =(int)(drand48() * 100);
    for (int i = 0; i < delay; i ++) {
        Delay();
    }
    int feeding_num = 0;
    while (feeding_num < feedings) {
        goto_sleep(wake_mother);
        delay =(int)(drand48() * 100);
        for (int i = 0; i < delay; i ++) {
            Delay();
        }
        buf_len = sprintf(buf, "Mother eagle is awoke by baby eagle %d and starts preparing food.\n", * awoken_by);
        write(1, buf, buf_len);
        delay =(int)(drand48() * 100);
        for (int i = 0; i < delay; i ++) {
            Delay();
        }
        buf_len = sprintf(buf, "Mother eagle says \"Feeding (%d)\"\n", feeding_num + 1);
        write(1, buf, buf_len);
        feeding_num ++;
        food_ready(full_avail_pots, num_pots, mother_done, awoken_by, feedings - feeding_num, mother_left, feedings);
        delay =(int)(drand48() * 100);
        for (int i = 0; i < delay; i ++) {
            Delay();
        }
    }
}

int prepend_spaces(char * buf, int num_spaces) {
    return sprintf(buf, "%.*s", num_spaces, "                         ");
}

void ready_to_eat(int baby_num, int num_babies, Semaphore * food_avail, int * full_avail_pots, int * curr_eating, Mutex * check_pots, Semaphore * mother_done, Semaphore * wake_mother, int * awoken_by, int * babies_exited, Semaphore * mother_left) {
    char buf[128] = {
        0
    };
    char * out = buf;
    int buf_len = prepend_spaces(out, baby_num);
    char tmp[128] = {
        0
    };
    buf_len += sprintf(tmp, "Baby eagle %d is ready to eat!\n", baby_num);
    strcat(out, tmp);
    check_pots->Lock();
    write(1, buf, buf_len);
    if (* full_avail_pots < 1 && * curr_eating < 1) {
        if (* awoken_by < 0) {
            * babies_exited += 1;
            mother_left->Signal();
            Exit();
        }
        * awoken_by = baby_num;
        buf_len = prepend_spaces(out, baby_num);
        buf_len += sprintf(tmp, "Baby eagle %d sees all feeding pots are empty and wakes up the mother.\n", * awoken_by);
        strcat(out, tmp);
        write(1, buf, buf_len);
        wake_mother->Signal();
        mother_done->Wait();
        int count = * full_avail_pots;
        for (int i = 0; i < count; i ++) {
            food_avail->Signal();
        }
    }
    check_pots->Unlock();
    food_avail->Wait();
    check_pots->Lock();
    buf_len = prepend_spaces(out, baby_num);
    buf_len += sprintf(tmp, "Baby eagle %d is eating using feeding pot %d.\n", baby_num, * full_avail_pots);
    strcat(out, tmp);
    write(1, buf, buf_len);
    * full_avail_pots -= 1;
    * curr_eating += 1;
    check_pots->Unlock();
}

void finish_eating(int baby_num, Semaphore * food_avail, int * curr_eating, Mutex * check_pots) {
    char buf[256] = {
        0
    };
    char * out = buf;
    int buf_len = prepend_spaces(out, baby_num);
    char tmp[64] = {
        0
    };
    buf_len += sprintf(tmp, "Baby eagle %d finishes eating.\n", baby_num);
    strcat(out, tmp);
    check_pots->Lock();
    write(1, buf, buf_len);
    * curr_eating -= 1;
    check_pots->Unlock();
}

void BabyThread::ThreadFunc() {
    Thread::ThreadFunc();
    char buf[256] = {
        0
    };
    char * out = buf;
    int buf_len = prepend_spaces(out, baby_num);
    char tmp[128] = {
        0
    };
    int tmp_len = sprintf(tmp, "Baby eagle %d started.\n", baby_num);
    buf_len += tmp_len;
    strcat(out, tmp);
    write(1, buf, buf_len);
    while (1) {
        int delay =(int)(drand48() * 200);
        for (int i = 0; i < delay; i ++) {
            Delay();
        }
        ready_to_eat(baby_num, num_babies, food_avail, full_avail_pots, curr_eating, check_pots, mother_done, wake_mother, awoken_by, babies_exited, mother_left);
        delay =(int)(drand48() * 200);
        for (int i = 0; i < delay; i ++) {
            Delay();
        }
        finish_eating(baby_num, food_avail, curr_eating, check_pots);
    }
}
