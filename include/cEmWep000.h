#ifndef CEMWEP000_H
#define CEMWEP000_H

#include "types.h"
#include "cEmWep.h"
#include "vec.h"

class cEmWep000 : public cEmWep
{
public:
    virtual void move();
    void emWepR0_move();
    void emWepR0_die();
    cEmWep000() { setWorkType(WORK_TYPE_WEP); }
    virtual ~cEmWep000() {}
    virtual void sp_init() { copyMtx(startMat, getWMat2()); }

    MTX startMat; /* 0x6D0: where it was at the start */
    /* size 0x710 */
};

#endif
