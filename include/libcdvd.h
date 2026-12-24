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

#ifdef __cplusplus
extern "C" {
#endif
int sceCdReadClock(sceCdCLOCK* clock);
#ifdef __cplusplus
}
#endif

#endif
