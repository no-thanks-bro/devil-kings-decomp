//@ Task_chain__FPv Task_exit__Fv Task_sleep__FUc
#include "sample.h"

struct ThreadParam
{
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    u32 attr;
    u32 option;
    int waitThreads;
    u8 field_0x28[8];
};

extern "C" {
int SignalSema(int sema);
int SleepThread();
int ExitDeleteThread();
}

enum
{
    TASK_SLEEP = 1,
    TASK_CHAIN = 2,
    TASK_EXIT = 16
};

struct TASK
{
    s32 thread;            /* 0x00 */
    s32 field_0x04;        /* 0x04 */
    u16 status;            /* 0x08 */
    u16 wait;              /* 0x0A */
    u8 field_0x0C[0xC];    /* 0x0C */
    ThreadParam param;     /* 0x18 */
};
extern TASK *pCTask;
extern int RotateSignal;

void Task_chain(void *func)
{
    pCTask->status = TASK_CHAIN;
    pCTask->param.entry = func;
    SignalSema(RotateSignal);
    ExitDeleteThread();
}

void Task_sleep(u8 count)
{
    pCTask->wait = count;
    pCTask->status = TASK_SLEEP;
    SignalSema(RotateSignal);
    SleepThread();
}

void Task_exit()
{
    pCTask->status = TASK_EXIT;
    SignalSema(RotateSignal);
}
