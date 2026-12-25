#ifndef CIDPOLYCHAR_H
#define CIDPOLYCHAR_H

#include "cIdPoly4FT.h"

/* A quad with a texture that has several palettes, such as a letter. */
class cIdPolyChar : public cIdPoly4FT
{
public:
    cIdPolyChar();
    cIdPolyChar(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot);
    virtual ~cIdPolyChar();
    void SetClutNo(int no);
    virtual int Trans(u32 *packet, u32 *end);
    virtual int SetOT();

    void SetRealTimeFlag(int flag) { realTimeFlag = flag; }

    int clutNo; /* 0x120: number of the 16-colour palette, for the field CSA of the GS register TEX0 */
    /* size 0x130 */
};

#endif
