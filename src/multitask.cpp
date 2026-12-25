/* The game's tasks: threads of the kernel that take turns, passed on with a semaphore. */
#include "multitask.h"
#include "libc.h"
#include "stdio.h"

enum
{
    TASK_STACK_TOP = 0x2000000, /* the end of the memory; the stacks lie below it */
    TASK_PRIORITY = 32          /* the first task's; the others follow */
};

extern int _gp;

TASK Task[TASK_MAX];
TASK *pCTask;
SemaParam Sema;
int RotateSignal;
SemaParam Sema_sce;
int RotateSignal_sce;

static int stackSize[TASK_MAX] = { 0x20000, 0x2000, 0x8000, 0x2000 };

/* Loads nothing in the finished game. */
static void OverLay_load(void *address, u32 fileNo)
{
}

void scheduler_main()
{
    TASK *task = Task;
    for (u32 i = 0; i < TASK_MAX; i++, task++) {
        pCTask = task;
        switch (task->status) {
        case TASK_EXIT:
            task->status = TASK_FREE;
            TerminateThread(task->thread);
            DeleteThread(task->thread);
            break;
        case TASK_START:
            task->thread = CreateThread(&task->param);
            StartThread(task->thread, NULL);
            goto run; /* runs at once, without the wait of a sleeping task */
        case TASK_SLEEP:
            if (--task->wait != 0)
                break;
            WakeupThread(task->thread);
            /* fall through */
        case TASK_WAKE:
        run:
            task->status = TASK_RUN;
            WaitSema(RotateSignal);
            break;
        }
        if (task->status == TASK_RUN)
            Task_kill(i);
    }
}

void Task_execute(u8 no, void *func)
{
    TASK *task = &Task[no];
    task->param.entry = func;
    task->param.stack = task->stack;
    task->param.stackSize = task->stackSize;
    task->param.initPriority = no + TASK_PRIORITY;
    task->param.gpReg = &_gp;
    task->status = TASK_START;
}

void Task_chain(void *func)
{
    pCTask->status = TASK_START;
    pCTask->param.entry = func;
    SignalSema(RotateSignal);
    ExitDeleteThread();
}

void Task_kill(u8 no)
{
    TASK *task = &Task[no];
    if (task->status != TASK_FREE) {
        task->status = TASK_FREE;
        TerminateThread(task->thread);
        DeleteThread(task->thread);
    }
}

void Task_exit()
{
    pCTask->status = TASK_EXIT;
    SignalSema(RotateSignal);
}

void Task_suspend(u32 no)
{
    Task[no].status |= TASK_SUSPEND;
}

void Task_signal(u32 no)
{
    Task[no].status &= ~TASK_SUSPEND;
}

void Task_sleep(u8 count)
{
    pCTask->wait = count;
    pCTask->status = TASK_SLEEP;
    SignalSema(RotateSignal);
    SleepThread();
}

u16 Task_status(u32 no)
{
    return Task[no].status;
}

void Task_lexecute(u8 no, void *func, void *address, u32 fileNo)
{
    if (OverLay_open(address, fileNo) < 0)
        scePrintf("overlay file open error : no.%d", fileNo);
    else
        Task_execute(no, func);
}

void Task_lchain(void *func, void *address, u32 fileNo)
{
    if (OverLay_open(address, fileNo) < 0)
        scePrintf("overlay file open error : no.%d", fileNo);
    else
        Task_chain(func);
}

int OverLay_open(void *address, u32 fileNo)
{
    OVERLAY_HEADER *header = (OVERLAY_HEADER *)address;
    OverLay_load(address, fileNo);
    FlushCache(INVALIDATE_ICACHE);
    int size = header->bssSize;
    if (size > 0)
        memset(address, 0, size);
    return 0;
}

void scheduler_init()
{
    u32 stack = TASK_STACK_TOP;
    for (u32 i = 0; i < TASK_MAX; i++) {
        Task[i].stackSize = stackSize[i];
        stack -= stackSize[i];
        Task[i].stack = (void *)stack;
        Task[i].status = TASK_FREE;
    }

    Sema.maxCount = 1;
    Sema.initCount = 0;
    RotateSignal = CreateSema(&Sema);

    Sema_sce.maxCount = 1;
    Sema_sce.initCount = 0;
    RotateSignal_sce = CreateSema(&Sema_sce);
}
