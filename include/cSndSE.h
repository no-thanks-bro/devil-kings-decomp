#ifndef CSNDSE_H
#define CSNDSE_H

#include "types.h"

/* The sound effects of the game. */
class cSndSE
{
public:
    void seReq2D(u32 bankNo, u32 no, int kind);
};

extern cSndSE SndSE;

#endif
