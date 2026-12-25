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

    int rageTime;         /* 0x1700: frames left; each hit by the player sets it to RAGE_TIME */
    u32 rageActNo;        /* 0x1704: number of hits received in the rage, up to RAGE_ACT_MAX - 1: selects the next list of actions */
    int rageAct;          /* 0x1708: 1 = this hit is already counted */
    /* size 0x1710 */
};

#endif
