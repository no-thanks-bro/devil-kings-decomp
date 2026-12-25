/* The memory card (Sony's libmc). */
#ifndef LIBMC_H
#define LIBMC_H

#include "types.h"

/* A date on the memory card */
typedef struct sceMcStDateTime
{
    u8 Resv2;
    u8 Sec;
    u8 Min;
    u8 Hour;
    u8 Day;
    u8 Month;
    u16 Year;
} sceMcStDateTime;

/* An entry of a directory */
typedef struct sceMcTblGetDir
{
    sceMcStDateTime _Create;
    sceMcStDateTime _Modify; /* 0x8 */
    u32 FileSizeByte;        /* 0x10 */
    u16 AttrFile;            /* 0x14 */
    u16 Reserve1;
    u32 Reserve2;
    u32 PdaAplNo;
    u8 EntryName[32];        /* 0x20 */
} __attribute__((aligned(64))) sceMcTblGetDir;

/* Results that the functions return through sceMcSync */
#define sceMcResSucceed 0
#define sceMcResChangedCard -1
#define sceMcResNoFormat -2
#define sceMcResFullDevice -3
#define sceMcResNoEntry -4
#define sceMcResDeniedPermit -5
#define sceMcResNotEmpty -6
#define sceMcResUpLimitHandle -7
#define sceMcResFailReplace -8

#define sceMcTypePS2 2

#ifdef __cplusplus
extern "C" {
#endif
int sceMcInit(void);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcGetDir(int port, int slot, const char *name, u32 mode, int maxent, sceMcTblGetDir *table);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcSeek(int fd, int offset, int mode);
int sceMcRead(int fd, void *buf, int size);
int sceMcWrite(int fd, const void *buf, int size);
int sceMcMkdir(int port, int slot, const char *name);
int sceMcFormat(int port, int slot);
#ifdef __cplusplus
}
#endif

#endif
