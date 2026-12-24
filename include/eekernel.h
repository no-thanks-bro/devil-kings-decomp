/* The kernel of the main processor (Sony's libkernel). */
#ifndef EEKERNEL_H
#define EEKERNEL_H

#include "types.h"

typedef struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;

#ifdef __cplusplus
extern "C" {
#endif
int CreateSema(SemaParam* param);
int DelayThread(u32 usec);
void FlushCache(int operation);
#ifdef __cplusplus
}
#endif

#endif
