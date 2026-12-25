#ifndef CEMWEP013_H
#define CEMWEP013_H

#include "types.h"
#include "cEmWep.h"
#include "vec.h"

class cEmWep013 : public cEmWep
{
public:
    enum /* wingKind */
    {
        WING_KIND_FLY = 0,      /* of a ninja in the air: it stays behind when he comes down */
        WING_KIND_HOU = 1,      /* of the ninjas of ARMY_HOUJO */
        WING_KIND_AKE = 2,      /* of two kinds of generals of ARMY_AKECHI */
        WING_KIND_HATA = 3      /* a flag */
    };

    virtual void move();
    void emWepR0_move();
    void emWepR0_die();
    void WingMove_Hou();
    void WingMove_Ake();
    void HataMove_Mae();
    cEmWep013() {}
    virtual ~cEmWep013() {}
    f32 get_WingAccl() { return wingAccl; }
    f32 get_WingPlus() { return wingPlus; }

    cEmBase *owner;      /* 0x6D0: only for WING_KIND_FLY and WING_KIND_HOU */
    u8 field_0x6d4[0xC]; /* 0x6D4: padding */
    VEC flyMove;         /* 0x6E0: how far it flies in a frame when its enemy is dead */
    VEC wingPos;         /* 0x6F0: where its second part is without the beating */
    f32 wingPlus;        /* 0x700: how far the part is from there */
    f32 wingAccl;        /* 0x704: what wingPlus gains in a frame */
    u8 wingKind;         /* 0x708 */
    /* size 0x710 */
};

#endif
