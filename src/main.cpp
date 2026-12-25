/* The start of the program and its main loop: once for each frame, with the change of the frame buffers. Also the random
   numbers. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "TxtReader2.h"
#include "main.h"
#include "cADX.h"
#include "cDLLManager.h"
#include "cFilter.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdStrManager.h"
#include "cMemory.h"
#include "cOriginParts.h"
#include "cPartsMangager.h"
#include "cScroll.h"
#include "caplib.h"
#include "cri_adx.h"
#include "eekernel.h"
#include "eeregs.h"
#include "eprintf.h"
#include "fade.h"
#include "global.h"
#include "libc.h"
#include "libdma.h"
#include "libgraph.h"
#include "libgs.h"
#include "main_sub.h"
#include "multitask.h"
#include "otw.h"
#include "pad.h"
#include "ps2.h"
#include "stdio.h"
#include "sub.h"
#include "eectrl.h"

#define SOURCE_FILE "D:/muhon/prog/main.cpp"

/* The position of the image on the screen. A pixel is 5 clocks of the display wide, a line of a field 2 lines high. */
enum
{
    DISPLAY_X = 636,
    DISPLAY_Y = 50,
    DISPLAY_PIXEL_W = 5,
    DISPLAY_PIXEL_H = 2
};

char Serial_no[] = "CAPCOM-Aug 23 2005-17:25:33-CAPCOM";
int Disp_ctr = 0;

classPS2 c_ps2;
cMemory Memory;
MAIN_WORK Main;
volatile u32 VSync_flg;
volatile int HSyncFlag;
int ProcOverFlag;
int All_tick;
int Debug_tick;
int Game_tick;
int Objmove_tick;
int Espmove_tick;
int Objtrans_tick;
int Fil_tick;
int AllDraw_tick;
int OtDraw_tick;
int After_tick;
int Move_tick;
int saveOtDraw_tick;
int saveMove_tick;
int hit_check_num;
int g_haiti_num;
int g_poly_num;

/* Sets everything to its state at the start of the program. */
static void Main_init(SYSTEM_WORK *sys);

/* The main loop runs once per frame: it waits for the vertical blank, shows the finished image, runs the tasks
   (scheduler_main()) and draws what they have added to the drawing chains. The _tick variables are times in lines of the
   display, counted by timer 0. */
int main()
{
    SYSTEM_WORK *sys = &Sys;

    DLLManager.init();
    Main_init(sys);
    Main_draw_clear();
    Main.vsyncNum = 1;
    *GS_CSR |= GS_CSR_VSINT;
    *T0_MODE = TIMER_COUNT | TIMER_GATE_VBLANK | TIMER_CLOCK_HBLANK;
    while (1) {
        capGsDBuffDc *dbuff;

        if (Flg_ck(Sys.sysFlag, SYS_STAGE)) {
            dbuff = &sys->dbuff;
            while (VSync_flg < Main.vsyncNum)
                sys->oddField = sceGsSyncV(0) == 0;
        } else {
            dbuff = &sys->dbuff;
            ADXM_WaitVsync();
        }
        *T0_COUNT = 0;
        All_tick = *T0_COUNT;
        AllDraw_tick = *T0_COUNT;
        Debug_tick = *T0_COUNT;
        if (Disp_ctr != 0) {
            if (--Disp_ctr == 0) {
                sys->dbuff.disp[1].env.pmode.EN2 = 1;
                sys->dbuff.disp[0].env.pmode.EN2 = 1;
            }
        }
        /* The rectangle that Main_draw_ot() has drawn goes to where the second display circuit reads it. */
        if (Flg_ck(Sys.sysFlag, SYS_RECT_OUT)) {
            MoveImage2(VinfoSub[VRAM_COCKPIT].addr, Main.rectW >> 6, SCE_GS_PSMCT32, 0, 0, VinfoSub[VRAM_STENCIL].addr, 8,
                       SCE_GS_PSMCT32, Main.rectX, Main.rectY, Main.rectW, Main.rectH);
        }
        ProcOverFlag = 0;
        if (VSync_flg > Main.vsyncNum)
            ProcOverFlag = 1;
        VSync_flg = 0;
        MainGsSwapDBuffDc(dbuff, sys->bufferNo);
        sys->bufferNo ^= 1;
        sys->frame++;
        c_ps2.execute();
        Sys.sysFlagOld[0] = Sys.sysFlag[0];
        Sys.stopFlagOld[0] = Sys.stopFlag[0];
        Sys.stopFlagOld[1] = Sys.stopFlag[1];
        scheduler_main();
        All_tick -= *T0_COUNT;
        Main_draw_ot();
        AllDraw_tick -= *T0_COUNT;
        Main_draw_clear();
        Debug_tick -= *T0_COUNT;
    }
}

static void Main_loading_vsync();
static int Main_Get_Hsync(int cause);
static volatile int gsCsr;

/* The handler of the vertical blank. */
int Main_Get_Vsync(int cause)
{
    VSync_flg++;
    Sys.vsyncCount++;
    Adx.vsyncIntrFunc();
    gsCsr = *GS_CSR;
    Sys.oddField = !((gsCsr >> GS_CSR_FIELD_SHIFT) & 1);
    if (Flg_ck(Sys.sysFlag, SYS_LOADING))
        Main_loading_vsync();
    ExitHandler();
    return 1;
}

/* While something is loaded, the handler of the vertical blank draws the loading screen. */
static void Main_loading_vsync()
{
    VSync_flg = 0;
    Sys.bufferNo = Sys.nextBufferNo;
    MainGsSwapDBuffDc(&Sys.dbuff, Sys.bufferNo);
    Sys.bufferNo ^= 1;
    Sys.frame++;
    cOtw_tag.draw_otID2();
    cOtw_tag.initializeID();
    Game.loadingDispMove();
    iFlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);
    grIdDrawManager->Trans();
    grIdDrawManager->SetOT();
    iFlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);
    Sys.nextBufferNo = Sys.bufferNo;
    Sys.bufferNo = 0;
}

/* The handler of the timer that counts one line of the display. */
static int Main_Get_Hsync(int cause)
{
    HSyncFlag = 1;
    ExitHandler();
    return 0;
}

static void Main_init(SYSTEM_WORK *sys)
{
    memset(sys, 0, sizeof(SYSTEM_WORK));
    Set_bg_mode(1, 0, 0, 0);
    c_ps2.initialize();
    Sys.work = Memory.allocHeap(0x207000, cMemory::HEAP_FIXED, 0, 0x80, SOURCE_FILE, 896);
    Mem.packet = Memory.allocHeap(0x40000, cMemory::HEAP_FIXED, 0, 0x80, SOURCE_FILE, 897);
    Mem.buf = Memory.allocHeap(0x10000, cMemory::HEAP_FIXED, 0, 0x80, SOURCE_FILE, 898);
    InitContainer();
    MainGsSetDefDBuffDc(&sys->dbuff, SCE_GS_PSMCT32, 512, 224, 2, SCE_GS_PSMZ16S, 1, 1, 0);
    *(u64 *)&sys->dbuff.clear0.rgbaq = SCE_GS_SET_RGBAQ(0x20, 0x20, 0x20, 0, 0x3F800000);
    *(u64 *)&sys->dbuff.clear1.rgbaq = SCE_GS_SET_RGBAQ(0x20, 0x20, 0x20, 0, 0x3F800000);
    sys->plainDisp[0].dispfb.FBP = VinfoSub[VRAM_FRAME0].addr >> 5;
    sys->plainDisp[1].dispfb.FBP = (VinfoSub[VRAM_FRAME0].addr >> 5) + 0x40;
    sys->plainDisp[2].dispfb.FBP = VinfoSub[VRAM_STENCIL].addr >> 5;
    sys->plainDisp[3].dispfb.FBP = (VinfoSub[VRAM_STENCIL].addr >> 5) + 0x40;
    sys->plainDisp[3].smode2.FFMD = 1;
    sys->plainDisp[2].smode2.FFMD = 1;
    sys->plainDisp[1].smode2.FFMD = 1;
    sys->plainDisp[0].smode2.FFMD = 1;
    MainResetRect();
    scheduler_init();
    Adx.initStream();
    Vram_info_init();
    Vram_clr();
    Moji_init();
    Fade.init();
    Seed_set(0.298f);
    PadCheck.setAnalog2Digital(1);
    Task_execute(0, (void *)GameTask);
}

void Main_draw_clear()
{
    SYSTEM_WORK *sys = &Sys;

    Mem.packetNow = Mem.packet;
    ClearOt(sys->ot, SYS_OT_NUM);
    ClearOt(sys->mojiOt, SYS_OT_MOJI_NUM);
    ClearOt(sys->otFront, SYS_OT_FRONT_NUM);
    ClearOt(sys->otBack, SYS_OT_BACK_NUM);
    Moji_sys_init();
}

void Main_draw_test()
{
}

/* The frame buffer with this number, as a texture. */
inline VRAM_INFO *getFrameInfo(u32 no)
{
    if (no)
        return &Vinfo[1];
    return &Vinfo[0];
}

/* Draws the chains of this frame: the models and images, the texts, the fade. With SYS_RECT_OUT otFront follows, over a
   copy of the rectangle of MainSetRect() in the second buffer. */
void Main_draw_ot()
{
    SYSTEM_WORK *sys = &Sys;

    sceDmaSync((sceDmaChan *)D1_CHCR, 0, 0);
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    sceDmaSync((sceDmaChan *)D1_CHCR, 0, 0);
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    register QWORD *gif = SPR + 2;
    gif->d[0] = 0;
    gif->d[1] = SCE_GS_TEX1_2;
    gif = SPR + 3;
    gif->d[0] = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
    gif->d[1] = SCE_GS_ALPHA_2;
    gif = SPR + 4;
    gif->d[0] = SCE_GS_SET_CLAMP(SCE_GS_CLAMP, SCE_GS_CLAMP, 0, 0, 0, 0);
    gif->d[1] = SCE_GS_CLAMP_2;
    gif = SPR + 5;
    gif->d[0] = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 0);
    gif->d[1] = SCE_GS_ZBUF_2;
    gif = SPR;
    gif->d[0] = DMATAG_END | 5;
    gif->d[1] = 0;
    gif = SPR + 1;
    gif->d[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1);
    gif->d[1] = SCE_GIF_REG_AD;
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    sceDmaSend((sceDmaChan *)D2_CHCR, (void *)(SCRATCHPAD | SCRATCHPAD_DMA));
    DrawOt(&sys->ot[SYS_OT_NUM - 1]);
    Moji_env_set();
    DrawOt(&sys->mojiOt[SYS_OT_MOJI_NUM - 1]);
    Fade.trans();
    if (Flg_ck(sys->sysFlag, SYS_RECT_OUT)) {
        QWORD tag;

        gif = (QWORD *)((u32)&tag | UNCACHED);
        gif->w[0] = (*(u64 *)&sys->dbuff.giftag2 & 0x7FFF) + 1;
        gif->w[1] = (u32)&sys->dbuff.giftag2;
        gif->w[2] = 0;
        gif->w[3] = 0;
        sceDmaSend((sceDmaChan *)D2_CHCR, &tag);
        VRAM_INFO *info = getFrameInfo(sys->bufferNo);
        MoveImage(VinfoSub[VRAM_STENCIL].addr, info->tex0Field.TBP0, info->tex0Field.TBW, info->tex0Field.PSM, Main.rectX,
                  Main.rectY, Main.rectW, Main.rectH);
        LoadImageT32s(12);
        DrawOt(&sys->otFront[SYS_OT_FRONT_NUM - 1]);
        sceDmaSync((sceDmaChan *)D1_CHCR, 0, 0);
        sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    }
}

/* Shows a frame buffer. */
inline void putDispEnv(capGsDBuffDc *dbuff, int no)
{
    *GS_PMODE = *(u64 *)&dbuff->disp[no].env.pmode;
    *GS_SMODE2 = *(u64 *)&dbuff->disp[no].env.smode2;
    *GS_DISPFB2 = *(u64 *)&dbuff->disp[no].env.dispfb;
    *GS_DISPLAY2 = *(u64 *)&dbuff->disp[no].env.display;
    *GS_BGCOLOR = *(u64 *)&dbuff->disp[no].env.bgcolor;
    if (dbuff->disp[no].env.pmode.EN1) {
        *GS_DISPFB1 = dbuff->disp[no].dispfb1;
        *GS_DISPLAY1 = dbuff->disp[no].display1;
    }
}

/* Shows the frame buffer that is finished and sets the GS to draw into the other one; no: 0 or 1, which half of dbuff
   has the settings for it. */
void MainGsSwapDBuffDc(capGsDBuffDc *dbuff, int no)
{
    SYSTEM_WORK *sys = &Sys;
    u32 uncached = UNCACHED;

    if (dbuff->disp[0].env.smode2.FFMD) {
        int half = sys->oddField;

        if (no) {
            sceGsSetHalfOffset((sceGsDrawEnv1 *)((u32)&dbuff->draw11 | uncached), 0x800, 0x800, half);
            sceGsSetHalfOffset2((sceGsDrawEnv2 *)((u32)&dbuff->draw12 | uncached), 0x800, 0x800, half);
        } else {
            sceGsSetHalfOffset((sceGsDrawEnv1 *)((u32)&dbuff->draw01 | uncached), 0x800, 0x800, half);
            sceGsSetHalfOffset2((sceGsDrawEnv2 *)((u32)&dbuff->draw02 | uncached), 0x800, 0x800, half);
        }
        sceGsSetHalfOffset((sceGsDrawEnv1 *)(uncached | (u32)&dbuff->draw21), 0x800, 0x800, half);
        sceGsSetHalfOffset2((sceGsDrawEnv2 *)(uncached | (u32)&dbuff->draw22), 0x800, 0x800, half);
    }
    QWORD *tag = SPR;
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    if (no) {
        putDispEnv(dbuff, 1);
        tag->w[0] = (*(u64 *)&dbuff->giftag1 & 0x7FFF) + 1;
        tag->w[1] = (u32)&dbuff->giftag1;
    } else {
        putDispEnv(dbuff, 0);
        tag->w[0] = (*(u64 *)&dbuff->giftag0 & 0x7FFF) + 1;
        tag->w[1] = (u32)&dbuff->giftag0;
    }
    tag->w[2] = 0;
    tag->w[3] = 0;
    /* Waits until the next line of the display begins, before the GS gets the new settings. */
    if (!Flg_ck(Sys.sysFlag, SYS_LOADING)) {
        HSyncFlag = 0;
        u32 count = *T0_COUNT;
        *T0_COUNT = 0;
        *T0_COMP = 1;
        ((tT_MODE *)T0_MODE)->CLKS = TIMER_CLOCK_HBLANK;
        ((tT_MODE *)T0_MODE)->ZRET = 1;
        ((tT_MODE *)T0_MODE)->CMPE = 1;
        ((tT_MODE *)T0_MODE)->CUE = 0;
        int id = AddIntcHandler(INTC_TIM0, Main_Get_Hsync, 0);
        EnableIntc(INTC_TIM0);
        u64 start = GetTimerSystemTime();
        ((tT_MODE *)T0_MODE)->CUE = 1;
        while (HSyncFlag == 0) {
            if (GetTimerSystemTime() - start >= 28141) { /* three lines have passed: tries again */
                start = GetTimerSystemTime();
                *T0_COUNT = 0;
            }
        }
        DisableIntc(INTC_TIM0);
        RemoveIntcHandler(INTC_TIM0, id);
        *T0_MODE = TIMER_COUNT | TIMER_GATE_VBLANK | TIMER_CLOCK_HBLANK;
        *T0_COUNT = count;
    }
    sceDmaSend((sceDmaChan *)D2_CHCR, (void *)(SCRATCHPAD | SCRATCHPAD_DMA));
    if (no) {
        sys->dispNow = &dbuff->disp[1];
        sys->draw1Now = &dbuff->draw11;
        sys->draw2Now = &dbuff->draw12;
    } else {
        sys->dispNow = &dbuff->disp[0];
        sys->draw1Now = &dbuff->draw01;
        sys->draw2Now = &dbuff->draw02;
    }
}

/* rect: the second circuit is on; frame: full frames instead of fields. */
void MainGsSetDefDBuffDc(capGsDBuffDc *dbuff, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm, s16 clear, u32 rect, u32 frame)
{
    sceGsDBuffDc org;

    sceGsSetDefDBuffDc(&org, psm, w, h, ztest, zpsm, clear);
    org.disp[1].dispfb.FBP = 0x40;
    org.draw01.frame1.FBP = 0x40;
    org.draw02.frame2.FBP = 0x40;
    org.draw01.zbuf1.ZBP = VinfoSub[VRAM_ZBUFF].addr >> 5;
    org.draw02.zbuf2.ZBP = VinfoSub[VRAM_ZBUFF].addr >> 5;
    org.draw11.zbuf1.ZBP = VinfoSub[VRAM_ZBUFF].addr >> 5;
    org.draw12.zbuf2.ZBP = VinfoSub[VRAM_ZBUFF].addr >> 5;
    memcpy(dbuff, &org, sizeof(sceGsDispEnv));
    dbuff->disp[1].env = org.disp[1];
    if (rect) {
        dbuff->disp[0].env.pmode.EN1 = 1;
        dbuff->disp[1].env.pmode.EN1 = 1;
        dbuff->disp[0].env.pmode.MMOD = 1;
        dbuff->disp[1].env.pmode.MMOD = 1;
        dbuff->disp[1].env.pmode.ALP = 0xFF;
        int alp = 0xFF; /* FAKE: a variable for this one only; the game has the same value in two registers */
        dbuff->disp[0].env.pmode.ALP = alp;
    }
    dbuff->disp[0].dispfb1 = dbuff->disp[1].dispfb1 = SCE_GS_SET_DISPFB(VinfoSub[VRAM_COCKPIT].addr >> 5, 8, SCE_GS_PSMCT32, 0, 0);
    dbuff->disp[0].display1 = dbuff->disp[1].display1 = SCE_GS_SET_DISPLAY(DISPLAY_X, DISPLAY_Y, DISPLAY_PIXEL_W - 1, 0, 512 * DISPLAY_PIXEL_W - 1, 63);
    if (frame) {
        dbuff->disp[1].env.smode2.FFMD = 0;
        dbuff->disp[0].env.smode2.FFMD = 0;
        dbuff->disp[1].env.display.DH = 447;
        dbuff->disp[0].env.display.DH = 447;
    }
    dbuff->giftag0 = org.giftag0;
    dbuff->draw01 = org.draw01;
    dbuff->draw02 = org.draw02;
    dbuff->clear0 = org.clear0;
    dbuff->giftag1 = org.giftag1;
    dbuff->draw11 = org.draw11;
    dbuff->draw12 = org.draw12;
    dbuff->clear1 = org.clear1;
    dbuff->giftag2 = org.giftag1;
    dbuff->draw21 = org.draw11;
    dbuff->draw22 = org.draw12;
    dbuff->clear2 = org.clear1;
    *(u64 *)&dbuff->draw21.frame1 = *(u64 *)&dbuff->draw22.frame2 =
        SCE_GS_SET_FRAME(VinfoSub[VRAM_STENCIL].addr >> 5, 8, SCE_GS_PSMCT32, 0);
    dbuff->draw22.zbuf2.ZMSK = 1;
    dbuff->draw21.zbuf1.ZMSK = 1;
}

/* Shows a rectangle from a buffer of its own over the image, with the second display circuit of the GS (EN1, dispfb1,
   display1). Nothing calls it. */
void MainSetRect(u32 x, u32 y, u32 w, u32 h)
{
    capGsDBuffDc *dbuff = &Sys.dbuff;

    Flg_on(Sys.sysFlag, SYS_RECT_OUT);
    dbuff->disp[0].env.pmode.EN1 = 1;
    dbuff->disp[1].env.pmode.EN1 = 1;
    Main.rectX = x;
    Main.rectY = y;
    Main.rectW = w;
    Main.rectH = h;
    dbuff->disp[1].dispfb1 = SCE_GS_SET_DISPFB(VinfoSub[VRAM_COCKPIT].addr >> 5, w >> 6, SCE_GS_PSMCT32, 0, 0);
    dbuff->disp[0].dispfb1 = SCE_GS_SET_DISPFB(VinfoSub[VRAM_COCKPIT].addr >> 5, w >> 6, SCE_GS_PSMCT32, 0, 0);
    dbuff->disp[1].display1 = SCE_GS_SET_DISPLAY(DISPLAY_X + x * DISPLAY_PIXEL_W, DISPLAY_Y + y * DISPLAY_PIXEL_H, DISPLAY_PIXEL_W - 1, 0,
                                                 w * DISPLAY_PIXEL_W - 1, h * DISPLAY_PIXEL_H - 1);
    dbuff->disp[0].display1 = SCE_GS_SET_DISPLAY(DISPLAY_X + x * DISPLAY_PIXEL_W, DISPLAY_Y + y * DISPLAY_PIXEL_H, DISPLAY_PIXEL_W - 1, 0,
                                                 w * DISPLAY_PIXEL_W - 1, h * DISPLAY_PIXEL_H - 1);
}

/* Switches the second display circuit off, which only MainSetRect() uses; Main_init() calls
   it. */
void MainResetRect()
{
    capGsDBuffDc *dbuff = &Sys.dbuff;

    dbuff->disp[0].env.pmode.EN1 = 0;
    Flg_off(Sys.sysFlag, SYS_RECT_OUT);
    dbuff->disp[1].env.pmode.EN1 = 0;
}

/* The register TEX0 for an image without a palette. */
#define BUFFER_TEX0(addr, width, format, log2w, log2h) SCE_GS_SET_TEX0(addr, width, format, log2w, log2h, 1, 0, 0, 0, 0, 0, 0)

/* The buffers that the GS itself draws into, as textures. */
void Vram_info_init()
{
    VRAM_INFO *info = Vinfo;

    info->used = 1;
    info->isT32 = 0xFF;
    info->clutNum = 0;
    info->width = SCREEN_WIDTH;
    info->height = SCREEN_HEIGHT;
    info->image = NULL;
    info->tex0 = BUFFER_TEX0(VinfoSub[VRAM_FRAME0].addr, 8, SCE_GS_PSMCT32, Tim2GetLog2(512), 8);
    info->tex1 = 0;
    info++;
    info->used = 1;
    info->isT32 = 0xFF;
    info->clutNum = 0;
    info->width = SCREEN_WIDTH;
    info->height = SCREEN_HEIGHT;
    info->image = NULL;
    info->tex0 = BUFFER_TEX0(VinfoSub[VRAM_FRAME1].addr, 8, SCE_GS_PSMCT32, Tim2GetLog2(512), 8);
    info->tex1 = 0;
    info++;
    info->used = 1;
    info->isT32 = 0xFF;
    info->clutNum = 0;
    info->width = SCREEN_WIDTH;
    info->height = SCREEN_HEIGHT;
    info->image = NULL;
    info->tex0 = BUFFER_TEX0(VinfoSub[VRAM_ZBUFF].addr, 8, SCE_GS_PSMCT16S, Tim2GetLog2(512), 4);
    info->tex1 = 0;
    info++;
    info->used = 1;
    info->isT32 = 0xFF;
    info->clutNum = 0;
    info->width = SCREEN_WIDTH;
    info->height = SCREEN_HEIGHT;
    info->image = NULL;
    info->tex0 = BUFFER_TEX0(VinfoSub[VRAM_STENCIL].addr, 8, SCE_GS_PSMCT32, Tim2GetLog2(512), 8);
    info->tex1 = 0;
    info++;

    /* the same memory once more, as four images of 256 x 112 */
    u32 addr = VinfoSub[VRAM_STENCIL].addr;
    for (u32 i = 0; i < 4; i++) {
        info->used = 1;
        info->isT32 = 0xFF;
        info->clutNum = 0;
        info->width = 256;
        info->height = 112;
        info->image = NULL;
        info->tex0 = BUFFER_TEX0(addr, 4, SCE_GS_PSMCT32, 8, 7);
        info->tex1 = 0;
        info++;
        addr += 0x200;
    }
    info->used = 1;
    info->isT32 = 0xFF;
    info->clutNum = 0;
    info->width = 256;
    info->height = 112;
    info->image = NULL;
    info->tex0 = BUFFER_TEX0(VinfoSub[VRAM_BLUR].texAddr, 4, SCE_GS_PSMCT32, 8, 7);
    info->tex1 = 0;
}

void Main_malloc()
{
}

u32 Rnd()
{
    u32 value = (u16)Rnd_base * 5;

    Rnd_base = ((value & 0xFF) << 8) + ((value & 0xFF00) >> 8);
    return (u8)Rnd_base;
}

u32 GameRnd()
{
    return Rnd();
}

/* A random number from -1 to 1. */
f32 GameRand_set_sp1_1()
{
    return Rand_set_sp1_1();
}

/* A random number from 0 to 1. */
f32 GameRand_set_sp0_1()
{
    return Rand_set_sp0_1();
}

/* Room for everything whose number changes, before the game begins. */
void InitContainer()
{
    EmCtrl.emArrayInit();
    EmCtrl.emArrayMoveClear();
    g_rScr->InitVector();
    pScrSetWork->InitVector();
    grIdDrawManager->InitVector();
    grPartsManager->InitVector();
    cOriginParts::InitVector();
    grIdStrManager->InitVector();
    filter_sys.InitContener();
}

void DispBuildType()
{
    scePrintf("<><><><><><><><><><><><><><><><><><><><>\n");
    scePrintf("RELEASE BUILD.\n");
    scePrintf("<><><><><><><><><><><><><><><><><><><><>\n");
}
