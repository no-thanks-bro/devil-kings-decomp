/* Loads textures into the memory of the Graphics Synthesizer (GS). */
#ifndef CVRAM_H
#define CVRAM_H

#include <new>
#include "types.h"

class classVRAM
{
public:
    enum VRAM_SEND_TYPE
    {
        VRAM_SEND_TIM2 = 0, /* a TIM2 file */
        VRAM_SEND_T32 = 1, /* a T32 file, immediately */
        VRAM_SEND_T32_OT = 2, /* a T32 file, through the drawing chain, again in every frame */
        VRAM_SEND_MAX = 0x7fffffff
    };

    enum MAP
    {
        MAP_ID = 0, /* the menus */
        MAP_STAGE = 1
    };
    enum
    {
        NEXT_FREE = 0xFFFFFFFF, /* for addr and clutNo: after the last texture of its kind */
        SEND_AGAIN = 1 << 0     /* flag: send it even if it is already loaded */
    };

    classVRAM();
    ~classVRAM();
    void InitClutInfo();
    void init();
    void initCommonMap();
    void initStageMap();
    void initIDMap();
    u32 Mem2vram_addr_id(int fileNo, u32 *file, VRAM_SEND_TYPE type, u32 addr, u32 clutNo, int kind, u32 flag);
    int isAddOnArea(int kind);
    int IsTexSend(int fileNo);
    void SetTexFreeEnd(int fileNo);
    int IsTexFreeEnd(int fileNo);
    void FreeTexture(void *file, int fileNo);
    void ResetVramInfo(int kind, int fileNo);
    s16 Tex_dat_ck(int fileNo, u32 *file);
    int GetUsefulVramInfoNo(int kind);

    int count;            /* 0x00: number of files sent */
    int map;              /* 0x04: MAP */
    const char **nameTbl; /* 0x08: the names of the areas */
};

extern classVRAM cVram_work;

#endif
