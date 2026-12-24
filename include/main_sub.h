#ifndef MAIN_SUB_H
#define MAIN_SUB_H

#include "types.h"

extern int pStack_bak; /* 0x644500 ? */

void SetSpadStack();
void ResetSpadStack();
void Set_bg_mode(u32, u8, u8, u8);
void Reset_bg_mode();
void SetBlackFrameBuffer();

#endif
