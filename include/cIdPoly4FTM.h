#ifndef CIDPOLY4FTM_H
#define CIDPOLY4FTM_H

#include "cIdObject.h"
#include "libgraph.h"

/* A square with a texture that is changed all the time, such as the pictures of a movie. */
class cIdPoly4FTM : public cIdObject
{
public:
    void SetUV(f32 left, f32 top, f32 right, f32 bottom);
    void SetTexInfo(u32 addr, u32 width, u32 format, u32 widthBits, u32 heightBits)
    {
        tex0.TBP0 = addr;
        tex0.TBW = width >> 6;
        tex0.PSM = format;
        tex0.TW = widthBits;
        tex0.TH = heightBits;
    }

    u8 field_0xf0[0x28]; /* 0x0F0 */
    sceGsTex0 tex0; /* 0x118 */
};

#endif
