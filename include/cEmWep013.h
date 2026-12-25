#ifndef CEMWEP013_H
#define CEMWEP013_H

#include "types.h"
#include "cEmWep.h"
#include "vec.h"

/* What some enemies have on their backs: a kite, wings or a banner. */
class cEmWep013 : public cEmWep
{
public:
    enum /* wingKind */
    {
        WING_KIND_FLY = 0,      /* the kite of a flying ninja; it flies away when he lands */
        WING_KIND_HOU = 1,      /* the wings of the ninjas of ARMY_HOUJO */
        WING_KIND_AKE = 2,      /* the wings of two kinds of generals of ARMY_AKECHI */
        WING_KIND_HATA = 3      /* the banner on the back of a soldier with a horn */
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
    VEC flyMove;         /* 0x6E0: movement per frame after its owner has landed */
    VEC wingPos;         /* 0x6F0: rest position of the second joint */
    f32 wingPlus;        /* 0x700: distance of that joint from its rest position */
    f32 wingAccl;        /* 0x704: change of wingPlus per frame */
    u8 wingKind;         /* 0x708 */
    /* size 0x710 */
};

#endif
