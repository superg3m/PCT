#include <ThreadClass.h>
#include <iostream>
#include <sstream>
#include <cmath>
using namespace std;
static Semaphore MutLock("MutLock", 1);
static Semaphore MutLock2("MutLock2", 1);
static Semaphore Sleeping("Sleeping", 0);
static Semaphore AllEmpty("AllEmpty", 1);
static Semaphore FoodReady("FoodReady", 0);
static int pots = 0;
static int eating = 0;
static int they_who_wakes_mother = 0;
class Mama : public Thread {
    public: Mama(int pot_count, int t);
    private: int total_pots;
    int feed_count;
    stringstream print_buff;
    void ThreadFunc();
    void goto_sleep();
    void food_ready();
    void print_to_cout();
};
Mama::Mama(int pot_count, int t) {
    total_pots = pot_count;
    feed_count = t;
}

void Mama::print_to_cout() {
    cout << print_buff.str();
    print_buff.str("");
}

void Mama::goto_sleep() {
    cout << "Mother eagle takes a nap\n";
    Sleeping.Wait();
    print_buff << "Mother eagle is awoken by baby eagle " << they_who_wakes_mother << " and starts preparing food.\n";
    print_to_cout();
}

void Mama::food_ready() {
    FoodReady.Signal();
}

void Mama::ThreadFunc() {
    cout << "Mother eagle started.\n";
    for (int i = 0; i < feed_count; i ++) {
        goto_sleep();
        Delay();
        pots = total_pots;
        print_buff << "Mother eagle says \"Feeding (" << i + 1 << ")\"\n";
        print_to_cout();
        food_ready();
        Delay();
    }
    Sleeping.Wait();
    print_buff << "Mother eagle retires after serving " << feed_count << " feedings. Game ends!!!\n";
    print_to_cout();
}

class Baby : public Thread {
    public: Baby(int i);
    private: int my_num;
    int my_pot;
    stringstream print_buff;
    void ThreadFunc();
    void ready_to_eat();
    void finish_eating();
    void space_print();
    void print_to_cout();
};
Baby::Baby(int i) {
    my_num = i;
}

void Baby::space_print() {
    for (int i = 0; i < my_num; i ++) {
        print_buff << " ";
    }
}

void Baby::print_to_cout() {
    cout << print_buff.str();
    print_buff.str("");
}

void Baby::ready_to_eat() {
    MutLock.Wait();
    if (pots == 0) {
        AllEmpty.Wait();
        space_print();
        print_buff << "Baby eagle " << my_num << " sees that all the pots are empty and wakes up the mother.\n";
        print_to_cout();
        they_who_wakes_mother = my_num;
        Sleeping.Signal();
        FoodReady.Wait();
    }
    MutLock2.Wait();
    my_pot = pots;
    pots --;
    eating ++;
    MutLock2.Signal();
    MutLock.Signal();
}

void Baby::finish_eating() {
    MutLock2.Wait();
    eating --;
    space_print();
    print_buff << "Baby eagle " << my_num << " finishes eating.\n";
    print_to_cout();
    if (eating == 0 && pots == 0) {
        AllEmpty.Signal();
    }
    MutLock2.Signal();
}

void Baby::ThreadFunc() {
    space_print();
    print_buff << "Baby eagle " << my_num << " started.\n";
    print_to_cout();
    while (true) {
        space_print();
        print_buff << "Baby eagle " << my_num << " is ready to eat.\n";
        print_to_cout();
        ready_to_eat();
        space_print();
        print_buff << "Baby eagle " << my_num << " is eating using pot " << my_pot << ".\n";
        print_to_cout();
        Delay();
        finish_eating();
        Delay();
    }
}
