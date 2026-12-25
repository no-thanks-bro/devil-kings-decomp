#ifndef CEM02_H
#define CEM02_H

#include "types.h"
#include "cEm16.h"

/* The archers and the soldiers with a gun; the other types are a cEm16. */
class cEm02 : public cEm16
{
public:
    enum /* cObj::variant */
    {
        VARIANT_SPECIAL = 0x1, /* EM02_FLAG_SUWARI for a soldier with a gun, EM02_FLAG_FIRE for an archer */
        VARIANT_FIX_SHIFT = 1, /* the bits above it: */
        VARIANT_FIX = 1,       /* EM02_FLAG_FIX, if spType is set */
        VARIANT_FIX_ALWAYS = 2 /* EM02_FLAG_FIX and EM02_FLAG_NO_NIGE */
    };
    enum EM02_FLAG
    {
        EM02_FLAG_SUWARI = 0x1, /* shoots sitting */
        EM02_FLAG_FIX = 0x2,    /* stays where it is; an archer shoots straight ahead */
        EM02_FLAG_FIRE = 0x4,   /* its arrows burn */
        EM02_FLAG_NO_NIGE = 0x8 /* does not flee when the target comes near */
    };

    virtual void Initialize();
    virtual void r0_init();
    virtual void r0_move();
    void em02_r1_move_wait();
    void em02_r1_move_atk_wait();
    void em02_r1_move_move();
    void em02_r1_move_atk();
    void em02_r1_move_target();
    void em02_r1_move_go_home();
    virtual void em_Tobi_Shot();
    cEm02() {}
    virtual ~cEm02() {}

    u8 em02Flag;         /* 0x8A0: EM02_FLAG */
    u8 shotNum;          /* 0x8A1: how many more shots follow at once (EM_TYPE_YUMI_RENSYA) */
    u8 field_0x8a2[0xE]; /* 0x8A2: padding */
    /* size 0x8B0 or more */
};

#endif
