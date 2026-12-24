/* Sony's library for the disc. */
#ifndef LIBCDVD_H
#define LIBCDVD_H

#include "types.h"

/* All numbers in BCD */
typedef struct {
    u8 stat;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad;
    u8 day;
    u8 month;
    u8 year;
} sceCdCLOCK;

/* sceCdInit() */
enum { SCECdINIT = 0 };
/* sceCdMmode(): what kind of disc the game is on */
enum { SCECdCD = 1, SCECdDVD = 2 };

#ifdef __cplusplus
extern "C" {
#endif
int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdDiskReady(int mode);
int sceCdReadClock(sceCdCLOCK* clock);
#ifdef __cplusplus
}
#endif

#endif
