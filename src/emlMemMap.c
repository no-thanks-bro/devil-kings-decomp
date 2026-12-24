/* The memory of the sound chip: its pages and the banks in them, and the header (PHD) of each bank. */
#include "emlMemMap.h"
#include "cselib.h"
#include "eflSpuMap.h"

static const void *phd_addr[BANK_MAX];

int mlMemMapInit(const void *map)
{
    int i;
    int result;

    result = flSpuMapInit(map);
    if (result < 0) {
        return result;
    }
    for (i = 0; i < BANK_MAX; i++) {
        phd_addr[i] = NULL;
    }
    return 0;
}

int mlMemMapChgPage(u32 page)
{
    int result = flSpuMapChgPage(page);

    if (result < 0) {
        return result;
    }
    return 0;
}

u32 mlMemMapGetCurrPage()
{
    return flSpuMapGetCurrPage();
}

u32 mlMemMapGetBankAddr(u32 bank)
{
    return flSpuMapGetBankAddr(bank);
}

u32 mlMemMapGetBankSize(u32 bank)
{
    return flSpuMapGetBankSize(bank);
}

int mlMemMapSetPhdAddr(u32 bank, const void *phd)
{
    if (bank >= BANK_MAX) {
        return -1;
    }
    phd_addr[bank] = phd;
    return 0;
}

const void *mlMemMapGetPhdAddr(u32 bank)
{
    if (bank >= BANK_MAX) {
        return NULL;
    }
    return phd_addr[bank];
}
