#ifndef MAIN_SUB_H
#define MAIN_SUB_H

#include "types.h"

extern void *pStack_bak; /* the stack pointer in main memory, saved while the scratchpad is the stack */

/* Moves the stack to the scratchpad and back. */
void SetSpadStack();
void ResetSpadStack();
/* Sets the background colour; on: whether it is drawn at all. */
void Set_bg_mode(u32 on, u8 r, u8 g, u8 b);
void Reset_bg_mode();
void SetBlackFrameBuffer();

#endif
