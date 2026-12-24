/* The graphics synthesizer (Sony's libgraph). */
#ifndef LIBGRAPH_H
#define LIBGRAPH_H

#include "types.h"

/* Formats of pixels. */
enum {
    SCE_GS_PSMCT32 = 0,
    SCE_GS_PSMCT24 = 1,
    SCE_GS_PSMCT16 = 2,
    SCE_GS_PSMCT16S = 10,
    SCE_GS_PSMT8 = 19,
    SCE_GS_PSMT4 = 20,
    SCE_GS_PSMT8H = 27,
    SCE_GS_PSMT4HL = 36,
    SCE_GS_PSMT4HH = 44,
    SCE_GS_PSMZ32 = 48,
    SCE_GS_PSMZ24 = 49,
    SCE_GS_PSMZ16 = 50,
    SCE_GS_PSMZ16S = 58
};

/* Numbers of registers, as a GIF packet names them. */
enum {
    SCE_GS_TEX0_2 = 0x07,
    SCE_GS_TEX1_2 = 0x15,
    SCE_GS_TEXFLUSH = 0x3F,
    SCE_GS_ALPHA_2 = 0x43,
    SCE_GS_TEST_2 = 0x48,
    SCE_GS_BITBLTBUF = 0x50,
    SCE_GS_TRXPOS = 0x51,
    SCE_GS_TRXREG = 0x52,
    SCE_GS_TRXDIR = 0x53
};

/* The GS registers TEX0 and TEX1. */
typedef struct sceGsTex0 {
    u64 TBP0 : 14;
    u64 TBW : 6;
    u64 PSM : 6;
    u64 TW : 4;
    u64 TH : 4;
    u64 TCC : 1;
    u64 TFX : 2;
    u64 CBP : 14;
    u64 CPSM : 4;
    u64 CSM : 1;
    u64 CSA : 5;
    u64 CLD : 3;
} sceGsTex0;

typedef struct sceGsTex1 {
    u64 LCM : 1;
    u64 pad01 : 1;
    u64 MXL : 3;
    u64 MMAG : 1;
    u64 MMIN : 3;
    u64 MTBA : 1;
    u64 pad10 : 9;
    u64 L : 2;
    u64 pad21 : 11;
    u64 K : 12;
    u64 pad44 : 20;
} sceGsTex1;

/* Packets that move a picture to the GS and back. */
typedef struct sceGsLoadImage {
    u32 packet[24];
} __attribute__((aligned(16))) sceGsLoadImage;

typedef struct sceGsStoreImage {
    u32 packet[28];
} __attribute__((aligned(16))) sceGsStoreImage;

#ifdef __cplusplus
extern "C" {
#endif
int sceGsSyncPath(int mode, u32 timeout);
int sceGsSetDefLoadImage(sceGsLoadImage* image, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage* image, void* from);
int sceGsSetDefStoreImage(sceGsStoreImage* image, short sbp, short sbw, short spsm, short x, short y, short w, short h);
int sceGsExecStoreImage(sceGsStoreImage* image, void* to);
int sceGsSyncV(int mode);
#ifdef __cplusplus
}
#endif

#endif
