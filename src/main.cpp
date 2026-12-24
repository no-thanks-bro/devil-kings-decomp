#include "main.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "eekernel.h"
#include "eprintf.h"
#include "global.h"
#include "libgraph.h"
#include "libgs.h"
#include "otw.h"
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

INCLUDE_ASM(MainResetRect__Fv);

INCLUDE_ASM(Vram_info_init__Fv);

INCLUDE_ASM(Main_malloc__Fv);

INCLUDE_ASM(Rnd__Fv);

INCLUDE_ASM(GameRnd__Fv);

INCLUDE_ASM(GameRand_set_sp1_1__Fv);

INCLUDE_ASM(GameRand_set_sp0_1__Fv);

INCLUDE_ASM(InitContainer__Fv);

INCLUDE_ASM(DispBuildType__Fv);

INCLUDE_ASM(__static_initialization_and_destruction_0$main);

INCLUDE_ASM(_GLOBAL_$I$D__muhon_prog_main.cppC0aaaa);

INCLUDE_ASM(_GLOBAL_$D$D__muhon_prog_main.cpp4Qbaaa);
