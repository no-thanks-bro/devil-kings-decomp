/* Files and streams (CRI's ADX library for the PS2). */
#ifndef CRI_ADX_H
#define CRI_ADX_H

#include "types.h"

/* The file system on the disc */
struct ADXPS2_SPRM_DVD
{
    const char *rtdir;
    int field_0x04; /* 0x04: only set to 0 */
    int field_0x08; /* 0x08: only set to 0 */
    int field_0x0c; /* 0x0C: only set to 0 */
    int field_0x10; /* 0x10: only set to 0 */
};

/* The cache of the file list */
struct ADXPS2_FCACHE
{
    const char *fname;
    int maxfile; /* 0x4 */
    void *work;  /* 0x8 */
    int size;    /* 0xC */
};

/* An open file */
typedef void *ADXF;

/* A stream */
typedef void *ADXT;

/* Return values of ADXF_GetStat() and ADXF_GetPtStat() */
enum
{
    ADXF_STAT_STOP = 1,
    ADXF_STAT_READING = 2,
    ADXF_STAT_READEND = 3,
    ADXF_STAT_ERROR = 4
};

/* Return values of ADXT_GetStat() */
enum
{
    ADXT_STAT_STOP,
    ADXT_STAT_DECINFO,
    ADXT_STAT_PREP,
    ADXT_STAT_PLAYING,
    ADXT_STAT_DECEND,
    ADXT_STAT_PLAYEND,
    ADXT_STAT_ERROR
};

#define ADXF_SECTOR_SIZE 2048

/* The size of the buffer for the file table of an AFS archive with num files */
#define ADXF_CALC_PTINFO_LONG_SIZE(num) ((num) * 4 + 0x120)

extern "C" {
void ADXPS2_SetupDvdFs(ADXPS2_SPRM_DVD *param);
int ADXPS2_LoadFcacheDvd(ADXPS2_FCACHE *cache);
void ADXPS2_SetupVoice(int, int);
void ADXM_SetupThrd(void *param);
void ADXM_ShutdownThrd();
void ADXM_ExecMain();
int ADXM_WaitVsync();
void ADXM_ExecVint(int);
int ADXF_LoadPartitionFmgLongNw(int partition, const char *name, void *dir, void *info);
int ADXF_GetPtStat(int partition);
ADXF ADXF_OpenAfs(int partition, int file);
void ADXF_Close(ADXF adxf);
int ADXF_ReadNw(ADXF adxf, int sectors, void *buf);
int ADXF_GetStat(ADXF adxf);
int ADXF_GetFsizeSct(ADXF adxf);
void ADXT_Init();
void ADXT_Finish();
void ADXT_SetNumRetry(int num);
ADXT ADXT_Create(int max_nch, void *work, int size);
void ADXT_StartAfs(ADXT adxt, int partition, int file);
void ADXT_Stop(ADXT adxt);
void ADXT_Pause(ADXT adxt, int sw);
int ADXT_GetStat(ADXT adxt);
int ADXT_GetStatPause(ADXT adxt);
void ADXT_SetOutVol(ADXT adxt, int vol);
void ADXT_SetOutputMono(int sw);
}

#endif
