#ifndef CEMCTRL_H
#define CEMCTRL_H

#include "cEnemy.h"

/* All enemies that are in memory. */
class cEmCtrl
{
public:
    cEnemy *CreateEmWepE(eEmId id);
    void EmWepWorkDel(cEnemy *em);

    u8 field_0x000[0xF90];
    u32 seBankNo; /* 0xF90 */
    u8 field_0xf94[0xC0];
    u32 emDrawMax; /* 0x1054: how many enemies are drawn at once */
};

extern cEmCtrl EmCtrl;

#endif
