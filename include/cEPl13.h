#ifndef CEPL13_H
#define CEPL13_H

#include "types.h"
#include "cPl13.h"

class cEPl13 : public cPl13
{
public:
    enum
    {
        RAGE_TIME = 420,
        RAGE_ACT_MAX = 20
    };

    cEPl13();
    virtual ~cEPl13();
    virtual void sub_move();
    virtual void EmPl_Only_Initialize();

    int rageTime;         /* 0x1700: so many frames after a blow of the player it is far stronger */
    u32 rageActNo;        /* 0x1704: how many blows it has got: which list of actions follows */
    int rageAct;          /* 0x1708: this blow has already been counted */
    u8 field_0x170c[0x4]; /* 0x170C: not used by any function */
    /* size 0x1710 */
};

#endif
