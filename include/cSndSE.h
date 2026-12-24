#ifndef CSNDSE_H
#define CSNDSE_H

#include "types.h"

/* The sound effects of the game. */
class cSndSE
{
public:
    void seReq2D(u32 bankNo, u32 no, int kind);
    void seReq3D(u32 bankNo, u32 no, f32 *pos, u32 a, u32 b, u32 c, int kind);
    void setBankVolume(u32 bankNo, int volume);
};

extern cSndSE SndSE;

#endif
