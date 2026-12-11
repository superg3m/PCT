#include <ThreadClass.h>
class MotherThread : public Thread {
    public: MotherThread(int new_totalFeedings, int new_numPots, int new_numBabyEagles, int * new_signalingBabyEagle, bool * new_potFull, bool * new_noMoreFeedings, Semaphore * new_wakeUpSemaphore, Semaphore * new_potsRefilledSemaphore, Semaphore * new_babyFinishedSemaphore);
    private: int totalFeedings;
    int numPots;
    int numBabyEagles;
    int * signalingBabyEagle;
    bool * potFull;
    bool * noMoreFeedings;
    Semaphore * wakeUpSemaphore;
    Semaphore * potsRefilledSemaphore;
    Semaphore * babyFinishedSemaphore;
    int feedingCount;
    void ThreadFunc();
};
enum BabyStatus {
    PLAYING, EATING, HUNGRY
};
class BabyThread : public Thread {
    public: BabyThread(int new_babyNum, int new_numPots, int * new_signalingBabyEagle, bool * new_noMoreFeedings, bool * new_potFull, bool * new_potBeingEatenFrom, Semaphore * new_wakeUpSemaphore, Semaphore * new_potsRefilledSemaphore, Semaphore * new_babyFinishedSemaphore, Mutex * new_checkPotsMutex);
    private: int babyNum;
    int numPots;
    int * signalingBabyEagle;
    bool * noMoreFeedings;
    bool * potFull;
    bool * potBeingEatenFrom;
    Semaphore * wakeUpSemaphore;
    Semaphore * potsRefilledSemaphore;
    Semaphore * babyFinishedSemaphore;
    Mutex * checkPotsMutex;
    BabyStatus status;
    int eatingFromPot;
    void ThreadFunc();
    void reset_buf(stringstream * buf);
};
