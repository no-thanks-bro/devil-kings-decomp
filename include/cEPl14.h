#ifndef CEPL14_H
#define CEPL14_H

#include "types.h"
#include "cPl14.h"

class cEPl14 : public cPl14
{
public:
    cEPl14();
    virtual ~cEPl14();
    virtual void sub_move();
    virtual void EmPl_Only_Initialize();

    cPl *partner;                       /* 0x1700: Toshiie; when he is near, every second item is for him */
    cEmGroupInfo::EM_INFO *partnerInfo; /* 0x1704 */
    int time;                           /* 0x1708: always 0: it looks for the partner in each frame */
    int itemPartner;                    /* 0x170C: the next item is for the partner */
    int itemTimer;                      /* 0x1710: for how many frames it has gathered its strength (PL_RNO1_TAME) */
    /* size 0x1720 */
};

#endif
