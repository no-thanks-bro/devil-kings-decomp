#ifndef MAIN_SUB_H
#define MAIN_SUB_H

#include "types.h"

extern void *pStack_bak; /* the stack in the main memory, while the other one is used */

/* The stack on the scratchpad and back. */
void SetSpadStack();
void ResetSpadStack();
/* The colour behind everything; on: it is drawn at all. */
void Set_bg_mode(u32 on, u8 r, u8 g, u8 b);
void Reset_bg_mode();
void SetBlackFrameBuffer();

#endif
