/* The game's tasks: up to four threads that take turns, once per frame each. */
#ifndef MULTITASK_H
#define MULTITASK_H

#include <new>
#include "types.h"
#include "eekernel.h"

enum { TASK_MAX = 4 };

/* TASK::status */
enum
{
    TASK_FREE = 0,
    TASK_SLEEP = 1,     /* waits for TASK::wait turns */
    TASK_START = 2,     /* its thread is made at the next turn */
    TASK_WAKE = 4,      /* goes on at the next turn */
    TASK_EXIT = 16,     /* its thread is removed at the next turn */
    TASK_SUSPEND = 64,  /* bit: gets no turn */
    TASK_RUN = 127
};

struct TASK
{
    int thread;        /* 0x00 */
    u32 stackSize;     /* 0x04 */
    u16 status;        /* 0x08 */
    u16 wait;          /* 0x0A */
    void *stack;       /* 0x0C */
    u8 field_0x10[8];  /* 0x10: not used by any function */
    ThreadParam param; /* 0x18 */
};

struct OVERLAY_HEADER
{
    u8 field_0x00[0xC]; /* 0x00: not used by any function */
    u16 bssSize; /* 0x0C */
};

void scheduler_init();
void scheduler_main();
void Task_execute(u8 no, void *func);
void Task_chain(void *func);
void Task_kill(u8 no);
void Task_exit();
void Task_suspend(u32 no);
void Task_signal(u32 no);
void Task_sleep(u8 count);
u16 Task_status(u32 no);
void Task_lexecute(u8 no, void *func, void *address, u32 fileNo);
void Task_lchain(void *func, void *address, u32 fileNo);
int OverLay_open(void *address, u32 fileNo);

extern TASK Task[TASK_MAX];
extern TASK *pCTask;
extern SemaParam Sema;
extern int RotateSignal;
extern SemaParam Sema_sce;
extern int RotateSignal_sce;

#endif
