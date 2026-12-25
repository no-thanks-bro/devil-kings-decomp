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

    int rageTime;         /* 0x1700: frames left; each blow of the player sets it to RAGE_TIME */
    u32 rageActNo;        /* 0x1704: how many blows it has got in a rage, up to RAGE_ACT_MAX - 1: which list of actions follows */
    int rageAct;          /* 0x1708: this blow has already been counted */
    /* size 0x1710 */
};

#endif
