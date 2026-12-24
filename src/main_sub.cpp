#include "main_sub.h"
#include "cMemory.h"
#include "eekernel.h"
#include "global.h"
#include "libc.h"
#include "libgraph.h"
#include "libgs.h"
#include "include_asm.h"

#define SOURCE_FILE "D:/muhon/prog/main_sub.cpp"

enum
{
    NLOOP_NO_CLEAR = 16,
    NLOOP_CLEAR = 22
};

INCLUDE_ASM(SetSpadStack__Fv);

INCLUDE_ASM(ResetSpadStack__Fv);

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

/* Both pictures become black, in stripes of 16 dots. */
void SetBlackFrameBuffer()
{
    sceGsLoadImage image;
    int height = 224;
    u32 addr;
    int i;
    void *buffer = Memory.allocHeap(0x7000, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 264);

    memset(buffer, 0, 0x7000);
    addr = VinfoSub[VRAM_FRAME0].addr;
    for (i = 0; i < 32; i++) {
        sceGsSetDefLoadImage(&image, addr, 8, SCE_GS_PSMCT32, i * 16, 0, 16, height);
        FlushCache(0);
        sceGsExecLoadImage(&image, buffer);
    }
    addr = VinfoSub[VRAM_FRAME1].addr;
    for (i = 0; i < 32; i++) {
        sceGsSetDefLoadImage(&image, addr, 8, SCE_GS_PSMCT32, i * 16, 0, 16, height);
        FlushCache(0);
        sceGsExecLoadImage(&image, buffer);
    }
    Memory.freeHeap(buffer, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 282);
    Set_bg_mode(1, 0, 0, 0);
}
