/* Starting the console: the programs of the I/O processor, the display, sound, memory cards and controllers. */
#include "ps2.h"
#include "cADX.h"
#include "cMovie.h"
#include "cSndSE.h"
#include "global.h"
#include "libc.h"
#include "libcdvd.h"
#include "libdma.h"
#include "libgraph.h"
#include "main.h"
#include "mc.h"
#include "sif.h"
#include "sifdev.h"
#include "stdio.h"
#include "vec.h"

#define IOP_FILE(name) "cdrom0:\\LINKDATA\\MODULES\\" name ";1"

/* The time of one field (1/59.94 of a second), in ticks of the bus clock (147.456 MHz) */
#define VSYNC_TICKS 0x258A00

/* Would stand in for the vertical blank: a timer calls such a function again after the time that it returns. Nothing starts it. */
u64 timeralarmhandler(int id, u64 when, u64 now, void *arg, void *pc)
{
    Main_Get_Vsync(-1);
    return VSYNC_TICKS;
}

/* Restarts the I/O processor with the drivers from the disc, then sets up drawing, sound, movies, memory cards and
   controllers. A driver that cannot be loaded is tried again without end. */
void classPS2::initialize()
{
    sceSifInitRpc(0);
    while (!sceCdInit(SCECdINIT))
        ;
    sceCdMmode(SCECdDVD);
    sceCdDiskReady(0);
    if (!Flg_ck(Sys.debugFlag, DBG_IOP_REBOOT_OFF)) {
        while (!sceSifRebootIop(IOP_FILE("IOPRP300.IMG")))
            ;
        while (!sceSifSyncIop())
            ;
        sceFsReset();
        while (!sceCdInit(SCECdINIT))
            ;
        sceCdMmode(SCECdDVD);
        sceCdDiskReady(0);
    }
    sceSifInitRpc(0);
    if (sceSifInitIopHeap()) {
        scePrintf("Error:sceSifInitIopHeap Error\n");
        exit(-1);
    }
    while (sceSifLoadModule(IOP_FILE("SIO2MAN.IRX"), 0, "") < 0)
        ;
    while (sceSifLoadModule(IOP_FILE("PADMAN.IRX"), 0, "") < 0)
        ;
    while (sceSifLoadModule(IOP_FILE("MCMAN.IRX"), 0, "") < 0)
        ;
    while (sceSifLoadModule(IOP_FILE("MCSERV.IRX"), 0, "") < 0)
        ;
    while (sceSifLoadModule(IOP_FILE("LIBSD.IRX"), 0, NULL) < 0)
        ;
    while (sceSifLoadModule(IOP_FILE("SDRDRV.IRX"), 0, NULL) < 0)
        ;
    sceSifInitRpc(0);
    while (sceSifLoadModule(IOP_FILE("CSEALPHA.IRX"), 40, "thpri=30\0spudma=1\0spuinit=1") < 0)
        ;
    do {
        Adx.moduleId = sceSifLoadModule(IOP_FILE("CRI_ADXI.IRX"), 30, "thpri=39\0spucore=0\0sdinit=0");
    } while (Adx.moduleId < 0);

    sceDmaReset(1);
    sceVpu0Reset();
    sceGsResetPath();
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FRAME);
    Sys.oddField = !sceGsSyncV(0);
    Sys.vsyncCount = 0;
    sceGsSyncVCallback(Main_Get_Vsync);
    Adx.init();
    SndSE.init();
    Movie.init();
    mcInitialize();
    pad.init();
}

void classPS2::execute()
{
    pad.main();
}

void classPS2::terminate()
{
}
