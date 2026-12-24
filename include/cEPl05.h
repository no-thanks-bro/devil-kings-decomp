#ifndef CEPL05_H
#define CEPL05_H

#include "types.h"
#include "cPl05.h"

class cEPl05 : public cPl05
{
public:
    cEPl05();
    virtual ~cEPl05();
    virtual void sub_move();
    virtual void EmPl_Only_Initialize();
    virtual int cPl05_Keyck_ryuha0_0();
    virtual int cPl05_Keyck_ryuha0_1();
    virtual int cPl05_Keyck_ryuha0_2();
    virtual int cPl05_Keyck_ryuha1_0();
    virtual int cPl05_Keyck_ryuha3_0();
    virtual void pl_kaihi_move();
    virtual void r1_guarding_end_ck();

    u8 field_0x1710[0x10]; /* 0x1710: not used by any function */
    /* size 0x1720 */
};

#endif
