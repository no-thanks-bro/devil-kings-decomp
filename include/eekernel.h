/* The kernel of the main processor (Sony's libkernel). */
#ifndef EEKERNEL_H
#define EEKERNEL_H

#include "types.h"

typedef struct SemaParam
{
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;

typedef struct ThreadParam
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
    int waitType;
    int waitId;
    int wakeupCount;
} ThreadParam;

/* Causes of interrupts. */
enum
{
    INTC_TIM0 = 9
};

/* Channels of the DMA controller. */
enum
{
    DMAC_VIF1 = 1
};

#ifdef __cplusplus
extern "C" {
#endif
int EnableDmac(int channel);
int DisableDmac(int channel);
int EnableIntc(int cause);
int DisableIntc(int cause);
int AddIntcHandler(int cause, int (*handler)(int), int next);
int RemoveIntcHandler(int cause, int id);
u64 GetTimerSystemTime(void);
int CreateSema(SemaParam *param);
int SignalSema(int sema);
int WaitSema(int sema);
int CreateThread(ThreadParam *param);
int DeleteThread(int thread);
int StartThread(int thread, void *arg);
int TerminateThread(int thread);
int ExitDeleteThread(void);
int SleepThread(void);
int WakeupThread(int thread);
int DelayThread(u32 usec);
/* operation */
enum
{
    WRITEBACK_DCACHE = 0,
    INVALIDATE_ICACHE = 2
};
void FlushCache(int operation);
void iFlushCache(int operation);
#ifdef __cplusplus
}
#endif

#endif
