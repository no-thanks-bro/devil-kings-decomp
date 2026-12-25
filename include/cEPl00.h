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

    cEnemyHuman *partner;               /* 0x1700: while this ally is near, the attacks of cEPl00 are stronger; after its death they are weaker */
    cEmGroupInfo::EM_INFO *partnerInfo; /* 0x1704 */
    int time;                           /* 0x1708: 0 = the partner has not been looked for yet */
    /* size 0x1710 */
};

#endif
