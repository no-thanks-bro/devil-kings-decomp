#ifndef CEMWEP013_H
#define CEMWEP013_H

#include "types.h"
#include "cEmWep.h"
#include "vec.h"

class cEnemy;

class cEmWep013 : public cEmWep
{
public:
    virtual void move();
    void emWepR0_move();
    void emWepR0_die();
    void WingMove_Hou();
    void WingMove_Ake();
    void HataMove_Mae();
    inline cEmWep013(); /* inline, not written yet */
    virtual ~cEmWep013() {}
    f32 get_WingAccl() { return wingAccl; }
    f32 get_WingPlus() { return wingPlus; }

    cEnemy *field_0x6d0; /* 0x6D0 ? */
    u8 field_0x6d4[0xC]; /* 0x6D4 */
    int field_0x6e0;     /* 0x6E0 ? */
    f32 field_0x6e4;     /* 0x6E4 ? */
    f32 field_0x6e8;     /* 0x6E8 ? */
    f32 field_0x6ec;     /* 0x6EC ? */
    VEC field_0x6f0;     /* 0x6F0 ? */
    f32 wingPlus;        /* 0x700 */
    f32 wingAccl;        /* 0x704 */
    u8 field_0x708;      /* 0x708 */
    /* size 0x710 */
};

#endif
