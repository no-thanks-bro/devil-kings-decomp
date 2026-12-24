#ifndef EMLMEMMAP_H
#define EMLMEMMAP_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
int mlMemMapInit(const void* map);
int mlMemMapChgPage(u32 page);
u32 mlMemMapGetCurrPage();
u32 mlMemMapGetBankAddr(u32 bank);
u32 mlMemMapGetBankSize(u32 bank);
int mlMemMapSetPhdAddr(u32 bank, const void* phd);
const void* mlMemMapGetPhdAddr(u32 bank);
#ifdef __cplusplus
}
#endif

#endif
