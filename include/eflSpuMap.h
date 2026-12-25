#ifndef EFLSPUMAP_H
#define EFLSPUMAP_H

#include "types.h"

/* The memory of the sound chip, divided into banks. A map can have several divisions (pages). */

#ifdef __cplusplus
extern "C" {
#endif
int flSpuMapInit(const void *map);
int flSpuMapChgPage(u32 page);
u32 flSpuMapGetCurrPage();
u32 flSpuMapGetBankAddr(u32 bank);
u32 flSpuMapGetBankSize(u32 bank);
#ifdef __cplusplus
}
#endif

#endif
