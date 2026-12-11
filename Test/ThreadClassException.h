#ifndef _TC_EXCEPTION_H
#define _TC_EXCEPTION_H
#define TM_ERROR -1
#define TM_SUCCESS 0
#define ESBUF 1
#define SNOTOWNER 2
#define SNOID 3
#define NEGSSIZE 4
#define ERBUF 5
#define RNOTOWNER 6
#define RNOID 7
#define NEGRSIZE 8
#define RSSYNM2ONE 9
#define MUTEXOTL 10
#define MUTEXNOUNL 11
#define MTSID 12
#define UIDNO 13
#define NTNO 14
#define RDULNOTO 15
#define WRULNOTO 16
extern unsigned int err_no;
void GetLastErrMsg(const char * prefix);
class ThreadException {
    public: void mGetErrorMessage() {
    };
};
class ThreadProblem : public ThreadException {
    public: ThreadProblem(int arg_code);
};
class MutexProblem : public ThreadException {
    public: MutexProblem(int arg_code);
};
class SemaphoreProblem : public ThreadException {
    public: SemaphoreProblem(int arg_code);
};
class BarrierProblem : public ThreadException {
    public: BarrierProblem(int arg_code);
};
class RWLockProblem : public ThreadException {
    public: RWLockProblem(int arg_code);
};
class MonitorProblem : public ThreadException {
    public: MonitorProblem(int arg_code);
};
class ChannelProblem : public ThreadException {
    public: ChannelProblem(int arg_code);
};
#endif
