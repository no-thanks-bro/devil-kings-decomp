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

/* The part of the picture that is shown from a second place, and the speed. */
struct MAIN_WORK
{
    u16 rectX;    /* 0x0 */
    u16 rectY;    /* 0x2 */
    u16 rectW;    /* 0x4 */
    u16 rectH;    /* 0x6 */
    u32 vsyncNum; /* 0x8: vertical blanks for a frame */
};

extern MAIN_WORK Main;

struct capGsDBuffDc;
void MainGsSwapDBuffDc(capGsDBuffDc *dbuff, int no);
void Main_draw_clear();
void Main_draw_test();
/* Shows a part of the picture from the second place, and ends that. */
void MainSetRect(u32 x, u32 y, u32 w, u32 h);
void MainResetRect();
/* A number from 0 to 255. */
u32 Rnd();
void Main_malloc();
void InitContainer();
void DispBuildType();

extern MEM_WORK Mem;
extern u32 VSync_flg; /* vertical blanks since the last frame */

/* How long the parts of a frame take, for the developers. The timer counts up: the start minus the end, below zero. */
extern int All_tick;
extern int AllDraw_tick;
extern int Debug_tick;
extern int OtDraw_tick;
extern int Move_tick;
extern int Game_tick;
extern int Objmove_tick;
extern int Espmove_tick; /* the displays */
extern int Objtrans_tick;
extern int After_tick;
extern int Fil_tick;
extern int saveOtDraw_tick;
extern int saveMove_tick;

#endif
