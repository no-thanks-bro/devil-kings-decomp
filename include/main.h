#ifndef MAIN_H
#define MAIN_H

#include "types.h"

/* A number from 0 to 255. */
u32 GameRnd();
/* Random numbers for the course of the game, from 0 to 1 and from -1 to 1. */
f32 GameRand_set_sp0_1();
f32 GameRand_set_sp1_1();

/* The memory of the packets that ClearOt() and AddPrim() chain. */
struct MEM_WORK
{
    void *field_0x00; /* 0x00: 0x10000 bytes that nothing uses */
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
void MainGsSetDefDBuffDc(capGsDBuffDc *dbuff, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm, s16 clear, u32 rect, u32 frame);
void Vram_info_init();
void Main_draw_ot();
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

int Main_Get_Vsync(int cause);

extern char Serial_no[]; /* when this version was built */
extern MEM_WORK Mem;
extern int Disp_ctr;     /* frames until the picture is switched on */
extern volatile u32 VSync_flg;    /* vertical blanks since the last frame */
extern volatile int HSyncFlag;    /* the timer has seen the next line */
extern int ProcOverFlag;          /* the last frame took too long */

/* How long the parts of a frame take, for the developers. The timer counts up: the start minus the end, below zero. */
extern int All_tick;
extern int Debug_tick;
extern int Game_tick;
extern int Objmove_tick;
extern int Espmove_tick; /* the displays */
extern int Objtrans_tick;
extern int Fil_tick;
extern int AllDraw_tick;
extern int OtDraw_tick;
extern int After_tick;
extern int Move_tick;
extern int saveOtDraw_tick;
extern int saveMove_tick;

/* What the checks of cAtariData in one frame had to do. */
extern int hit_check_num; /* 0x6444EC */
extern int g_haiti_num;   /* 0x6444F0: objects */
extern int g_poly_num;    /* 0x6444F4: polygons */

#endif
