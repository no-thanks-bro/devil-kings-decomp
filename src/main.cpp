#include "main.h"
#include "cGame.h"
#include "caplib.h"
#include "cIdDrawManager.h"
#include "eekernel.h"
#include "eprintf.h"
#include "global.h"
#include "libgraph.h"
#include "libgs.h"
#include "otw.h"
#include "stdio.h"
#include "sub.h"
#include "include_asm.h"

INCLUDE_ASM(main);

INCLUDE_ASM(Main_Get_Vsync__Fi);

/* While something is loaded the vertical blank itself shows the picture for it. */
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
    iFlushCache(0);
    sceGsSyncPath(0, 0);
    grIdDrawManager->Trans();
    grIdDrawManager->SetOT();
    iFlushCache(0);
    sceGsSyncPath(0, 0);
    Sys.nextBufferNo = Sys.bufferNo;
    Sys.bufferNo = 0;
}

INCLUDE_ASM(func_001F8E18);

INCLUDE_ASM(func_001F8E38);

void Main_draw_clear()
{
    SYSTEM_WORK *sys = &Sys;

    Mem.packetNow = Mem.packet;
    ClearOt(sys->ot, 0x100);
    ClearOt(sys->mojiOt, 2);
    ClearOt(sys->otFront, 0x20);
    ClearOt(sys->otBack, 0x20);
    Moji_sys_init();
}

void Main_draw_test()
{
}

INCLUDE_ASM(Main_draw_ot__Fv);

INCLUDE_ASM(MainGsSwapDBuffDc__FP12capGsDBuffDci);

INCLUDE_ASM(MainGsSetDefDBuffDc__FP12capGsDBuffDcssssssUiUi);

INCLUDE_ASM(MainSetRect__FUiUiUiUi);

void MainResetRect()
{
    capGsDBuffDc *dbuff = &Sys.dbuff;

    dbuff->disp[0].pmode &= ~1;
    Flg_off(Sys.sysFlag, SYS_RECT_OUT);
    dbuff->disp[1].pmode &= ~1;
}

INCLUDE_ASM(Vram_info_init__Fv);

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

/* From -1 to 1. */
f32 GameRand_set_sp1_1()
{
    return Rand_set_sp1_1();
}

/* From 0 to 1. */
f32 GameRand_set_sp0_1()
{
    return Rand_set_sp0_1();
}

INCLUDE_ASM(InitContainer__Fv);

void DispBuildType()
{
    scePrintf("<><><><><><><><><><><><><><><><><><><><>\n");
    scePrintf("RELEASE BUILD.\n");
    scePrintf("<><><><><><><><><><><><><><><><><><><><>\n");
}

INCLUDE_ASM(__static_initialization_and_destruction_0$main);

INCLUDE_ASM(_GLOBAL_$I$D__muhon_prog_main.cppC0aaaa);

INCLUDE_ASM(_GLOBAL_$D$D__muhon_prog_main.cpp4Qbaaa);
