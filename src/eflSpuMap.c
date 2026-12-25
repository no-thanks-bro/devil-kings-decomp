/* The memory of the sound chip, divided into banks. */
#include "eflSpuMap.h"
#include "cselib.h"
#include "libc.h"

enum
{
    SPU_TOP = 0x5020, /* what is in front of it belongs to the system */
    SPU_END = 0x200000
};

/* One division of the sound memory */
typedef struct SPU_PAGE
{
    u32 size[BANK_MAX];
} SPU_PAGE;

typedef struct SPU_MAP
{
    char id[8]; /* "SPUMAPDT" */
    u32 page_num;
    u8 field_0x0c[4]; /* 0x0C: not used */
    SPU_PAGE page[1];
} SPU_MAP;

static const SPU_MAP *spu_map;

static struct
{
    u32 addr[BANK_MAX];
    u32 size[BANK_MAX];
    u32 field_0x80[2]; /* 0x80: not used */
} current;

static u32 page_no;
static u32 top_addr;

int flSpuMapInit(const void *map)
{
    u32 i;

    if (strncmp(map, "SPUMAPDT", 8) != 0) {
        return -1;
    }
    spu_map = map;
    page_no = 0;
    top_addr = SPU_TOP;
    for (i = 0; i < BANK_MAX; i++) {
        current.addr[i] = SPU_TOP;
        current.size[i] = 0;
    }
    flSpuMapChgPage(page_no);
    return 0;
}

int flSpuMapChgPage(u32 page)
{
    const SPU_PAGE *data;
    u32 addr;
    int i;

    if (page >= spu_map->page_num) {
        scePrintf("SPUMAPのページ指定で、ないページが指定されました。\n");
        return -1;
    }
    page_no = page;
    data = &spu_map->page[page];
    addr = top_addr;
    for (i = 0; i < BANK_MAX; i++) {
        current.addr[i] = addr;
        current.size[i] = data->size[i];
        if (current.addr[i] + current.size[i] > SPU_END) {
            scePrintf("SPUMAPのアドレスが変です\n");
            scePrintf("読込み先の先頭アドレス＋データサイズがSPUメモリサイズをオーバーしています。\n");
            return -1;
        }
        addr += data->size[i];
    }
    return 0;
}

u32 flSpuMapGetCurrPage()
{
    return page_no;
}

u32 flSpuMapGetBankAddr(u32 bank)
{
    if (bank >= BANK_MAX) {
        return 0;
    }
    return current.addr[bank];
}

u32 flSpuMapGetBankSize(u32 bank)
{
    if (bank >= BANK_MAX) {
        return 0;
    }
    return current.size[bank];
}
