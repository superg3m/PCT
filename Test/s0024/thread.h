class Baby: public Thread {
    public: Baby(int i, int m, int t, int * waker, int * feedcount, int * pot, int * potFinished);
    void ready_to_eat(int m, int * potFinished, int * waker, int * pot, int i);
    void finish_eating(int * potFinished, int * feedcount, int t, int i);
    private: int i;
    int m;
    int t;
    int * waker;
    int * feedcount;
    int * pot;
    int * potFinished;
    void ThreadFunc();
};
class Mother: public Thread {
    public: Mother(int m, int t, int n, int * feedcount, int * waker, int * pot, int * potFinished);
    void goto_sleep(int * waker);
    void food_ready(int * waker, int * feedcount, int m, int * pot, int * potFinished);
    private: int m;
    int t;
    int n;
    int * feedcount;
    int * waker;
    int * pot;
    int * potFinished;
    void ThreadFunc();
};
