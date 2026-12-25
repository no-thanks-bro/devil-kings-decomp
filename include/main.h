#ifndef MAIN_H
#define MAIN_H

#include "types.h"

/* Returns a random number from 0 to 255. */
u32 GameRnd();
/* Random numbers for the gameplay, from 0 to 1 and from -1 to 1. */
f32 GameRand_set_sp0_1();
f32 GameRand_set_sp1_1();

/* The memory for the packets of ClearOt() and AddPrim(). */
struct MEM_WORK
{
    void *buf;        /* 0x00: 0x10000 bytes, not used */
    void *packet;    /* 0x04: 0x40000 bytes */
    void *packetNow; /* 0x08 */
};

/* The part of the screen that is shown from a second buffer, and the frame rate. */
struct MAIN_WORK
{
    u16 rectX;    /* 0x0 */
    u16 rectY;    /* 0x2 */
    u16 rectW;    /* 0x4 */
    u16 rectH;    /* 0x6 */
    u32 vsyncNum; /* 0x8: vertical blanks per frame */
};

extern MAIN_WORK Main;

struct capGsDBuffDc;
void MainGsSwapDBuffDc(capGsDBuffDc *dbuff, int no);
void MainGsSetDefDBuffDc(capGsDBuffDc *dbuff, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm, s16 clear, u32 rect, u32 frame);
void Vram_info_init();
void Main_draw_ot();
void Main_draw_clear();
void Main_draw_test();
/* Shows a part of the screen from the second buffer, and switches that off. */
void MainSetRect(u32 x, u32 y, u32 w, u32 h);
void MainResetRect();
/* Returns a random number from 0 to 255. */
u32 Rnd();
void Main_malloc();
void InitContainer();
void DispBuildType();

int Main_Get_Vsync(int cause);

extern char Serial_no[]; /* date and time of the build */
extern MEM_WORK Mem;
extern int Disp_ctr;     /* frames until the display is switched on */
extern volatile u32 VSync_flg;    /* vertical blanks since the last frame */
extern volatile int HSyncFlag;    /* the timer has reached the next scanline */
extern int ProcOverFlag;          /* the last frame took too long */

/* Duration of the parts of a frame, for the developers. The timer counts up, so start minus end is negative. */
extern int All_tick;
extern int Debug_tick;
extern int Game_tick;
extern int Objmove_tick;
extern int Espmove_tick; /* cIdDrawManager: menus and displays */
extern int Objtrans_tick;
extern int Fil_tick;
extern int AllDraw_tick;
extern int OtDraw_tick;
extern int After_tick;
extern int Move_tick;
extern int saveOtDraw_tick;
extern int saveMove_tick;

/* How much the checks of cAtariData had to test in one frame. */
extern int hit_check_num; /* 0x6444EC */
extern int g_haiti_num;   /* 0x6444F0: objects */
extern int g_poly_num;    /* 0x6444F4: polygons */

#endif
