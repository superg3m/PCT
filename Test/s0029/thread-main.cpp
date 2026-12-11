#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <cstdio>
#include "thread.h"
#include <ThreadClass.h>
int get_arg(const std::string str, unsigned int * value) {
    int ret = 0;
    int read_value;
    try {
        read_value = std::stoi(str);
        ret =(read_value < 0);
        if (ret) std::cerr << "<E> Input cannot be negative" << std::endl;
    }
    catch (std::invalid_argument const & e) {
        ret = 1;
        std::cerr << "std::invalid_argument " << e.what() << "(" << str << ")" << std::endl;
    }
    catch (std::out_of_range const & e) {
        ret = 1;
        std::cerr << "std::out_of_range " << e.what() << "(" << str << ")" << std::endl;
    }
    * value = static_cast<unsigned int>(read_value);
    return ret;
}

unsigned int m, t;
int main(int argc, char * argv[]) {
    int ret = 0;
    unsigned int n;
    shared_ptr<MotherEagleThread> mother;
    std::vector<shared_ptr<BabyEagleThread>> babies;
    if (argc != 4) {
        if (argc != 1) {
            ret = 1;
            std::cerr << "<E> Too " <<(argc > 4 ? "many" : "few") << " arguments given." << std::endl;
        }
        std::cout << "Usage: prog4 m n t" << std::endl;
        return ret;
    }
    std::string argv1(argv[1]);
    std::string argv2(argv[2]);
    std::string argv3(argv[3]);
    ret += get_arg(argv1, & m);
    ret += get_arg(argv2, & n);
    ret += get_arg(argv3, & t);
    if (ret != 0) {
        std::cerr << "<E> One or more arguments are invalid." << std::endl;
        return 1;
    }
    if (m == 0) m = 10;
    if (n == 0) n = 10;
    if (t == 0) t = 10;
    if (m > n || n > 20) {
        std::cout << m << " " << n << " " << t << std::endl;
        std::cerr << "<E> Arguments are out of range" << std::endl;
        return 1;
    }
    std::printf("MAIN: There are %d baby eagles, %d feeing pots, and %d feedings.                \nMAIN: Game Starts!!!!!\n", n, m, t);
    std::fflush(stdout);
    std::vector<feeding_pot> feeding_pots(m, EMPTY);
    auto pot_pointer = std::make_shared<std::vector<feeding_pot>>(feeding_pots);
    mother = std::make_shared<MotherEagleThread>(pot_pointer);
    for (int i = 0; i < n; i ++) {
        babies.push_back(std::make_shared<BabyEagleThread>(i + 1, pot_pointer));
        babies[i]->Begin();
    }
    mother->Begin();
    for (auto baby : babies) {
        baby->Join();
        baby->ThreadName.freeze(false);
    }
    mother->Join();
    mother->ThreadName.freeze(false);
    babies.clear();
    babies.shrink_to_fit();
    return 0;
}
