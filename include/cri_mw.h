/* Movies (CRI's Sofdec library for the PS2). */
#ifndef CRI_MW_H
#define CRI_MW_H

#include "types.h"

struct MWPLY_OBJ;
typedef MWPLY_OBJ *MWPLY;

struct MWPLY_VTBL
{
    u8 field_0x00[0x14];        /* 0x00: not used, functions that the game does not call */
    void (*Destroy)(MWPLY ply); /* 0x14 */
    u8 field_0x18[0x8];         /* 0x18: not used, functions that the game does not call */
    int (*GetStat)(MWPLY ply); /* 0x20 */
    u8 field_0x24[0x4];                   /* 0x24: not used, functions that the game does not call */
    void (*Pause)(MWPLY ply, int sw);     /* 0x28 */
    void (*SetOutVol)(MWPLY ply, int vol); /* 0x2C */
};

struct MWPLY_OBJ
{
    MWPLY_VTBL *vtbl;
};

/* Return values of GetStat() */
enum
{
    MWE_PLY_STAT_STOP,
    MWE_PLY_STAT_PREP,
    MWE_PLY_STAT_PLAYING,
    MWE_PLY_STAT_PLAYEND,
    MWE_PLY_STAT_ERROR
};

#define mwPlyDestroy(ply) ((ply)->vtbl->Destroy(ply))
#define mwPlyGetStat(ply) ((ply)->vtbl->GetStat(ply))
#define mwPlyPause(ply, sw) ((ply)->vtbl->Pause((ply), (sw)))
#define mwPlySetOutVol(ply, vol) ((ply)->vtbl->SetOutVol((ply), (vol)))

/* The parameters for initialising the library */
struct MwsfdInitPrm
{
    float vhz;       /* vertical frequency of the display in Hz */
    int disp_cycle;  /* 0x4 */
    int disp_latency; /* 0x8 */
    int dec_svr;     /* 0xC */
    int rsv[4];
};

/* The parameters for creating a player */
struct MwsfdCrePrm
{
    int ftype;
    int max_bps;    /* 0x4 */
    int max_width;  /* 0x8 */
    int max_height; /* 0xC */
    int nfrm_pool_wk; /* 0x10 */
    int max_stm;    /* 0x14 */
    void *work;     /* 0x18 */
    int wksize;     /* 0x1C */
    int compo_mode; /* 0x20 */
    int rsv[3];
};

/* The header of a movie file */
struct MwsfdHdrInf
{
    int playable;
    int ftype;
    int width;  /* 0x8 */
    int height; /* 0xC */
    int rsv[8];
};

/* A frame of a movie */
struct MwsfdFrmObj
{
    void *bufadr;
    int fmt;
    int width;  /* 0x8 */
    int height; /* 0xC */
    int field_0x10[4]; /* 0x10: not used */
    int frmno;  /* 0x20 */
    int field_0x24; /* 0x24: padding */
    long time;  /* 0x28 */
    long field_0x30[11]; /* 0x30: not used */
};

extern "C" {
void mwPlySwitchToIdle();
void mwPlyInitSfdFx(MwsfdInitPrm *prm);
int mwPlyCalcWorkCprmSfd(MwsfdCrePrm *prm);
MWPLY mwPlyCreateSofdec(MwsfdCrePrm *prm);
void mwPlyGetHdrInf(void *buf, int size, MwsfdHdrInf *info);
void mwPlyGetCurFrm(MWPLY ply, MwsfdFrmObj *frame);
void mwPlyRelCurFrm(MWPLY ply);
int mwPlyGetTotalFrmNum(MWPLY ply);
void mwPlyStartAfs(MWPLY ply, int partition, int file);
void mwPlyStartAfsLp(MWPLY ply, int partition, int file);
int mwPlyIsPause(MWPLY ply);
int mwPlyIsSvrBdr();
void mwPlyEntryAfs(MWPLY ply, int partition, int file);
void mwPlyStartSeamless(MWPLY ply);
void mwPlyReleaseSeamless(MWPLY ply);
/* the stream that the player reads from */
void *MWSFD_GetStmHn(MWPLY ply);
int MWSTM_GetReadFlg(void *stream);
void MWSTM_ReqStop(void *stream);
}

#endif
