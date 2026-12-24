#ifndef CEPL00_H
#define CEPL00_H

#include "types.h"
#include "cPl00.h"

class cEPl00 : public cPl00
{
public:
    cEPl00();
    virtual ~cEPl00();
    virtual void sub_move();
    virtual void EmPl_Only_Initialize();

    cEnemyHuman *partner;               /* 0x1700: GUESS: near this one it is stronger */
    cEmGroupInfo::EM_INFO *partnerInfo; /* 0x1704 */
    int time;                           /* 0x1708: frames; at 0 it looks for the partner */
    u8 field_0x170c[0x4];               /* 0x170C: not used by any function */
    /* size 0x1710 */
};

#endif
