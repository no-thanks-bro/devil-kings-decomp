#ifndef MAIN_H
#define MAIN_H

#include "types.h"

/* A number from 0 to 255. */
u32 GameRnd();

/* The memory of the packets that ClearOt() and AddPrim() chain. */
struct MEM_WORK
{
    void *field_0x00;
    void *packet;    /* 0x04: 0x40000 bytes */
    void *packetNow; /* 0x08 */
};

struct capGsDBuffDc;
void MainGsSwapDBuffDc(capGsDBuffDc *dbuff, int no);
void Main_draw_clear();
void Main_draw_test();

extern MEM_WORK Mem;
extern u32 VSync_flg; /* vertical blanks since the last frame */

/* How long the parts of a frame take, for the developers. The timer counts up: the start minus the end, below zero. */
extern int All_tick;
extern int AllDraw_tick;
extern int Debug_tick;
extern int OtDraw_tick;
extern int Move_tick;
extern int Game_tick;
extern int Objtrans_tick;
extern int After_tick;
extern int Fil_tick;
extern int saveOtDraw_tick;
extern int saveMove_tick;

#endif
