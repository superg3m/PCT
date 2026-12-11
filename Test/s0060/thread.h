#include <ThreadClass.h>
class BabyThread : public Thread {
    private: int babyId;
    public: BabyThread(int id);
    void ThreadFunc() override;
};
class MotherThread : public Thread {
    private: int currentFeedCount;
    int maxFeedCycles;
    int totalBabies;
    public: MotherThread(int pots, int babies, int maxFeeds);
    void ThreadFunc() override;
};
