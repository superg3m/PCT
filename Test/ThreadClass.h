#ifndef _THREADCLASS_H
#define _THREADCLASS_H
#ifndef _CPP_BACKWARD_BACKWARD_WARNING_H
#define _CPP_BACKWARD_BACKWARD_WARNING_H 1
#endif
#include "ThreadClassException.h"
#include "ThreadClassPrototype.h"
#ifdef SOLARIS_THREAD
#include <thread.h>
#include <synch.h>
#endif
#ifdef PTHREAD
#include <pthread.h>
#include <signal.h>
#include <sched.h>
#include <semaphore.h>
#endif
#ifdef WIN32_THREAD
#include <windows.h>
#include <process.h>
#else
#include <unistd.h>
#include <time.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#endif
#include <sys/types.h>
#include <stdlib.h>
#include <iostream>
#include <queue>
#include "ThreadType.h"
#include <mtuStrstream.h>
using namespace std;
#define SUCCESS 0
#define FAILURE 1
#define NO_OWNER 0
#define FIND 1
#define NOTFIND 0
#define BARRIER_LAST 1
#define BARRIER_NORMAL 0
#define DEFAULT_RANDOMNUMBER 10
#define MAX_SEMVALUE 500
#define EMPTY_CHANNEL -1
#define NOT_SET_SENDER 0
#define NOT_SET_RECVER 0
#define NOT_SENDER 4
#define NOT_RECVER 5
#define NO_MESSAGE 6
#define ZERO_CAPACITY 0
#define INFINITE_CAPACITY -1
#ifndef _TM_MONITOR_TYPE_
#define _TM_MONITOR_TYPE_
#define HOARE 0
#define MESA 1
#endif
typedef void * Channel_Message_t;
enum channelstatus_t {
    IDLE, BUSY
};
void Exit();
class Thread {
    public: void Begin(int, char *);
    int Suspend(int, char *);
    int Resume(int, char *);
    int Join(int, char *);
    void ThrYield(void);
    void Delay(unsigned int Number = DEFAULT_RANDOMNUMBER);
    void Exit(void);
    void SendUserMessage(char * message, int color, int, char *);
    public: Thread_t GetID() const;
    int GetUserID();
    int GetNumThreads();
    protected: Thread(const char * name = "noname");
    ~ Thread();
    protected: virtual void ThreadFunc();
    protected: Thread_t RealThreadId;
    Thread_t ParentThreadId;
    int UserDefinedThreadId;
    public: mtu_ostrstream ThreadName;
    private: int destroyed;
    int started;
#if defined(WIN32_THREAD)
    HANDLE hThread;
    static unsigned _stdcall Real_func(void * t);
#elif defined(SOLARIS_THREAD) || defined(PTHREAD) || defined(mtuTHREAD)
    static void Real_func(void *);
#endif
    private: void start();
};
class Mutex {
    public: Mutex(const char * name = "noname", int Locked = 0);
    ~ Mutex();
    void SetMutexName(const char * name);
    int Lock(int, char *);
    int Unlock(int, char *);
    bool IsLocked();
    private: mtu_strstream MutexName;
    int MutexId;
    bool bIsLocked;
    TM_MUTEX_DECLARE(mutex);
};
class Semaphore {
    public: Semaphore(const char * name = "noname", int value = 0);
    ~ Semaphore();
    int Wait(int, char *);
    int Signal(int, char *);
    private: mtu_strstream SemaName;
    int SemaphoreId;
    TM_SEMAPHORE_DECLARE(semaphore);
};
class Monitor {
    protected: class Condition {
        public: Condition(const char * name);
        ~ Condition();
        void Broadcast(int, char *);
        void Signal(int, char *);
        void Wait(int, char *);
        bool IsEmpty(int, char *);
        private: mtu_strstream ConditionName;
        int ConditionId;
        int ConditionWaitingCount;
        TM_SEMAPHORE_DECLARE(condition);
    };
    public: Monitor(const char * name = "noname", int type = HOARE);
    ~ Monitor();
    void MonitorBegin(int, char *);
    void MonitorEnd(int, char *);
    private: int MonitorType;
    int MonitorId;
    mtu_strstream MonitorName;
    TM_SEMAPHORE_DECLARE(monitor_sem);
    friend class Monitor::Condition;
};
typedef struct _ChannelMsg_t {
    Thread_t senderThreadId;
    size_t msg_size;
    char * msg_data;
}

ChannelMsg_t;
class ChannelMsgQueue {
    public: ChannelMsgQueue(char * name, int capacity);
    ~ ChannelMsgQueue();
    int Send(void *, size_t, int, char *);
    int Receive(void *, size_t, int, char *);
    int Capacity();
    bool isEmpty();
    private: std::queue<ChannelMsg_t> msg_queue;
    int capacity;
    TM_SEMAPHORE_DECLARE(msg_notfull);
    TM_SEMAPHORE_DECLARE(msg_notempty);
    TM_SEMAPHORE_DECLARE(msg_accesslock);
    int ChannelMsgQueueId;
    mtu_strstream MessageQName;
};
class Channel {
    public: Channel(const char * name, int capacity);
    Channel(const char * name, int sender_uid, int recver_uid, int capacity);
    ~ Channel();
    virtual int Send(void *, size_t, int, char *) {
        return 0;
    }
    virtual int Receive(void *, size_t, int, char *) {
        return 0;
    }
    int Capacity();
    bool IsChannelEmpty();
    void SetChannelName(const char * name);
    protected: mtu_strstream ChannelName;
    protected: int ChannelId;
    int sender_thread_uid;
    int recver_thread_uid;
    bool is_sender_set;
    bool is_recver_set;
    ChannelMsgQueue * channelMsqQueue;
};
class SynOneToOneChannel : public Channel {
    public: SynOneToOneChannel(const char * name = "noname");
    SynOneToOneChannel(const char * name, int sender_uid, int recver_uid);
    ~ SynOneToOneChannel();
    int Send(void *, size_t, int, char *);
    int Receive(void *, size_t, int, char *);
    private: TM_SEMAPHORE_DECLARE(sem_recver_arrived);
};
class AsynOneToOneChannel : public Channel {
    public: AsynOneToOneChannel(const char * name = "noname", int capacity = INFINITE_CAPACITY);
    AsynOneToOneChannel(const char * name, int sender_uid, int recver_uid, int capacity = INFINITE_CAPACITY);
    ~ AsynOneToOneChannel();
    int Send(void *, size_t, int, char *);
    int Receive(void *, size_t, int, char *);
    private:
};
#ifdef TM_IN_DEVELOPEMENT
#define _THREADCLASS_CPP
#endif
#ifndef _THREADCLASS_CPP
#define Begin() Begin(__LINE__, __FILE__)
#define Join() Join(__LINE__, __FILE__)
#define Suspend() Suspend(__LINE__, __FILE__)
#define Resume() Resume(__LINE__, __FILE__)
#define SendUserMessage(MESSAGE, COLOR) SendUserMessage(MESSAGE, COLOR,__LINE__, __FILE__)
#define Signal() Signal(__LINE__, __FILE__)
#define Broadcast() Broadcast(__LINE__, __FILE__)
#define Trywait() Trywait(__LINE__, __FILE__)
#define Wait() Wait(__LINE__, __FILE__)
#define PriorityWait(Priority) PriorityWait(Priority, __LINE__, __FILE__)
#define PrioritySignal() PrioritySignal(__LINE__, __FILE__)
#define IsEmpty() IsEmpty(__LINE__, __FILE__)
#define Lock() Lock(__LINE__, __FILE__)
#define Trylock() Trylock(__LINE__, __FILE__)
#define Unlock() Unlock(__LINE__, __FILE__)
#define Readerlock() Readerlock(__LINE__, __FILE__)
#define Writerlock() Writerlock(__LINE__, __FILE__)
#define WriterUnlock() WriterUnlock(__LINE__, __FILE__)
#define ReaderUnlock() ReaderUnlock(__LINE__, __FILE__)
#define MonitorBegin() MonitorBegin(__LINE__, __FILE__)
#define MonitorEnd() MonitorEnd(__LINE__, __FILE__)
#define Send(x, y) Send(x, y, __LINE__, __FILE__)
#define Receive(x, y) Receive(x, y, __LINE__, __FILE__)
#define NonBlockingRecv(x, y) NonBlockingRecv(x, y, __LINE__, __FILE__)
#define TopologySend(X,Y,Z) TopologySend(X,Y,Z, __LINE__, __FILE__)
#define TopologyReceive(X,Y,Z) TopologyReceive(X,Y,Z, __LINE__, __FILE__)
#define UserDefinedThreadID UserDefinedThreadId
#endif
#endif
