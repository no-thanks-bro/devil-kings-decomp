/* Loads textures into the memory of the graphics synthesizer (GS). */
#ifndef CVRAM_H
#define CVRAM_H

#include <new>
#include "types.h"

class classVRAM
{
public:
    enum VRAM_SEND_TYPE
    {
        VRAM_SEND_1 = 1,
        VRAM_SEND_MAX = 0x7fffffff
    };

    u32 Mem2vram_addr_id(int fileNo, u32 *file, VRAM_SEND_TYPE type, u32 addr, u32 clutNo, int kind, u32 no);
};

extern classVRAM cVram_work;

#endif
