/* The background colour, a black frame buffer, and a stack on the scratchpad. */
#include "main_sub.h"
#include "cMemory.h"
#include "eekernel.h"
#include "global.h"
#include "libc.h"
#include "libgraph.h"
#include "libgs.h"
#include "eectrl.h"
#include "eeregs.h"

#define SOURCE_FILE "D:/muhon/prog/main_sub.cpp"

enum
{
    NLOOP_NO_CLEAR = 16,
    NLOOP_CLEAR = 22
};

enum
{
    SCRATCHPAD_STACK_TOP = 0x3FF0, /* 16 bytes below the end of the scratchpad */
    STRIPE_WIDTH = 16,
    STRIPE_BUFFER_SIZE = STRIPE_WIDTH * SCREEN_HEIGHT * 8 /* twice what a stripe needs */
};

void *pStack_bak;

void SetSpadStack()
{
    Flg_on(Sys.sysFlag, SYS_SCRATCH);
    changeStack(&pStack_bak, (void *)(SCRATCHPAD + SCRATCHPAD_STACK_TOP));
}

void ResetSpadStack()
{
    Flg_off(Sys.sysFlag, SYS_SCRATCH);
    restoreStack(pStack_bak);
}

void Set_bg_mode(u32 on, u8 r, u8 g, u8 b)
{
    Sys.bgModeOld = Sys.bgMode;
    Sys.bgROld = Sys.dbuff.clear0.rgbaq.R;
    Sys.bgGOld = Sys.dbuff.clear0.rgbaq.G;
    Sys.bgBOld = Sys.dbuff.clear0.rgbaq.B;
    Sys.bgMode = on;
    switch (on) {
    case 0:
        Sys.dbuff.giftag1.NLOOP = NLOOP_NO_CLEAR;
        Sys.dbuff.giftag0.NLOOP = NLOOP_NO_CLEAR;
        break;
    case 1:
        Sys.dbuff.giftag1.NLOOP = NLOOP_CLEAR;
        Sys.dbuff.giftag0.NLOOP = NLOOP_CLEAR;
        Sys.dbuff.clear1.rgbaq.R = r;
        Sys.dbuff.clear1.rgbaq.G = g;
        Sys.dbuff.clear1.rgbaq.B = b;
        Sys.dbuff.clear0.rgbaq.R = r;
        Sys.dbuff.clear0.rgbaq.G = g;
        Sys.dbuff.clear0.rgbaq.B = b;
        break;
    }
}

void Reset_bg_mode()
{
    Sys.bgMode = Sys.bgModeOld;
    Sys.dbuff.clear1.rgbaq.R = Sys.bgROld;
    Sys.dbuff.clear1.rgbaq.G = Sys.bgGOld;
    Sys.dbuff.clear1.rgbaq.B = Sys.bgBOld;
    Sys.dbuff.clear0.rgbaq.R = Sys.bgROld;
    Sys.dbuff.clear0.rgbaq.G = Sys.bgGOld;
    Sys.dbuff.clear0.rgbaq.B = Sys.bgBOld;
    switch (Sys.bgMode) {
    case 0:
        Sys.dbuff.giftag1.NLOOP = NLOOP_NO_CLEAR;
        Sys.dbuff.giftag0.NLOOP = NLOOP_NO_CLEAR;
        break;
    case 1:
        Sys.dbuff.giftag1.NLOOP = NLOOP_CLEAR;
        Sys.dbuff.giftag0.NLOOP = NLOOP_CLEAR;
        break;
    }
}

/* Both frame buffers become black, in stripes of 16 pixels, and the background colour too. */
void SetBlackFrameBuffer()
{
    sceGsLoadImage image;
    int height = SCREEN_HEIGHT;
    u32 addr;
    int i;
    void *buffer = Memory.allocHeap(STRIPE_BUFFER_SIZE, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 264);

    memset(buffer, 0, STRIPE_BUFFER_SIZE);
    addr = VinfoSub[VRAM_FRAME0].addr;
    for (i = 0; i < SCREEN_WIDTH / STRIPE_WIDTH; i++) {
        sceGsSetDefLoadImage(&image, addr, SCREEN_WIDTH / 64, SCE_GS_PSMCT32, i * STRIPE_WIDTH, 0, STRIPE_WIDTH, height);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&image, buffer);
    }
    addr = VinfoSub[VRAM_FRAME1].addr;
    for (i = 0; i < SCREEN_WIDTH / STRIPE_WIDTH; i++) {
        sceGsSetDefLoadImage(&image, addr, SCREEN_WIDTH / 64, SCE_GS_PSMCT32, i * STRIPE_WIDTH, 0, STRIPE_WIDTH, height);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&image, buffer);
    }
    Memory.freeHeap(buffer, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 282);
    Set_bg_mode(1, 0, 0, 0);
}
