#include <cstdint>
#include <cstdlib>
#include <ThreadClass.h>
#include <vector>
#include <sstream>
#include <memory>
#include <stdexcept>
void write_all(std::stringstream & ss) {
    const auto str = ss.str();
    const auto written = write(STDOUT_FILENO, str.c_str(), str.length());
    if (written < str.length()) {
        throw std::runtime_error("failed to print entire string!");
    }
    ss = {
    };
}

class FeedingPots {
    private: Mutex mutex;
    Semaphore semaphore;
    uint32_t pots_max;
    uint32_t pots_full;
    public: FeedingPots(uint32_t pots_max) : pots_max(pots_max), semaphore({
        "pots_full", 0
    }) {
    }
    FeedingPots(const FeedingPots & other) = delete;
    FeedingPots(FeedingPots && other) = delete;
    void reset() {
        this->mutex.Lock();
        this->pots_full = this->pots_max;
        this->semaphore.Signal();
    }
    bool eat() {
        this->mutex.Lock();
        if (this->pots_full == 0) {
            this->mutex.Unlock();
            return false;
        }
        this->pots_full -= 1;
        this->mutex.Unlock();
        return true;
    }
    void wait() {
        this->semaphore.Wait();
    }
};
class MotherEagleThread : public Thread {
    private: FeedingPots * pots;
    Semaphore wake_up;
    uintptr_t feedings_left;
    public: MotherEagleThread(uint32_t feedings_left) : feedings_left(feedings_left) {
    }
    void ThreadFunc() {
        if (this->feedings_left == 0) {
            this->Exit();
        } while (true) {
            this->pots->reset();
            this->feedings_left -= 1;
            if (this->feedings_left == 0) {
                this->Exit();
            }
            this->wake_up.Wait();
        }
    }
    void wake() {
        this->wake_up.Signal();
    }
};
class BabyEagleThread : public Thread {
    private: FeedingPots * pots;
    MotherEagleThread * mother;
    uintptr_t id;
    BabyEagleThread * next;
    public: BabyEagleThread(uintptr_t id, FeedingPots * pots, MotherEagleThread * mother) : id(id), pots(pots), mother(mother) {
    }
    BabyEagleThread(const BabyEagleThread & other) = delete;
    BabyEagleThread(BabyEagleThread && other) = delete;
    void ThreadFunc() {
        std::stringstream ss;
        for (auto i = 0; i < id + 1; i ++) {
            ss << " ";
        }
        ss << "Baby eagle " << id + 1 << " started." << std::endl;
        write_all(ss);
        while (this->pots->eat()) {
        }
        this->mother->wake();
        this->pots->wait();
    }
    void append(BabyEagleThread * thread) {
        if (this->next != nullptr) {
            thread->next = this->next->next;
        }
        this->next = thread;
    }
    BabyEagleThread * getNext() {
        return this->next;
    }
};
int main(int argc, const char * const * argv) {
    std::stringstream ss;
    if (argc <= 3) {
        ss << "not enough arguments!" << std::endl;
        write_all(ss);
        return EXIT_FAILURE;
    }
    const auto feeding_pot_count = std::atoi(argv[1]);
    const auto baby_eagle_count = std::atoi(argv[2]);
    const auto feeding_count = std::atoi(argv[3]);
    ss << "MAIN: There are 10 baby eagles, 5 feeding pots, and 8 feedings." << std::endl << "MAIN: Game starts!!!!!" << std::endl;
    write_all(ss);
    FeedingPots pots(feeding_pot_count);
    MotherEagleThread mother(feeding_count);
    const auto babies = new BabyEagleThread(0, & pots, & mother);
    for (auto id = 1; id < baby_eagle_count; id ++) {
        const auto baby = new BabyEagleThread(id, & pots, & mother);
        babies->append(baby);
    }
    mother.Join();
    auto baby = babies;
    while (baby) {
        std::cout << "baby" << std::endl;
        baby->Join();
        const auto next = baby->getNext();
        baby = next;
    }
    std::cout << "hi!" << std::endl;
    return EXIT_SUCCESS;
}
