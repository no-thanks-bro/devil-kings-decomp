#ifndef CPLWEP0905_H
#define CPLWEP0905_H

#include "types.h"
#include "cPlWep.h"
#include "vec.h"

class ATK_CK_WORK;

class cPlWep0905 : public cPlWep
{
public:
    cPlWep0905();
    virtual ~cPlWep0905();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r0_move();
    void r1_bunshin();
    void r1_sp();
    void r1_typhoon();
    virtual void attackPosScale(u32, VEC &, ATK_CK_WORK &);
    void set_motion();
    void get_motion();
    void set_position();
    void get_position();
    void set_kage_pos(u8, f32 *, f32);
    void set_app_kage_pos(f32, f32);
    void set_sp_kage_pos(s16, f32);
    int bunshin_end_ck();
    int typhoon_end_ck();
    void set_typhoon_pos(f32, f32);
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }

    u8 field_0xb80;      /* 0xB80 */
    s8 field_0xb81;      /* 0xB81 ? */
    u8 field_0xb82[0x2]; /* 0xB82 */
    int field_0xb84;     /* 0xB84 */
    u8 field_0xb88;      /* 0xB88 */
    u8 field_0xb89;      /* 0xB89 */
    u8 field_0xb8a;      /* 0xB8A */
    u8 field_0xb8b;      /* 0xB8B ? */
    int field_0xb8c;     /* 0xB8C ? */
    int field_0xb90;     /* 0xB90 ? */
    s8 field_0xb94;      /* 0xB94 ? */
    u8 field_0xb95;      /* 0xB95 ? */
    u8 field_0xb96[0xA]; /* 0xB96 */
    VEC field_0xba0;     /* 0xBA0 ? */
    f32 field_0xbb0;     /* 0xBB0 */
    int field_0xbb4;     /* 0xBB4 ? */
    int field_0xbb8;     /* 0xBB8 ? */
    u8 field_0xbbc[0x4]; /* 0xBBC */
    f32 field_0xbc0;     /* 0xBC0 ? */
    f32 field_0xbc4;     /* 0xBC4 ? */
    f32 field_0xbc8;     /* 0xBC8 ? */
    u16 field_0xbcc;     /* 0xBCC ? */
    u8 field_0xbce;      /* 0xBCE ? */
    u8 field_0xbcf[0x1]; /* 0xBCF */
    s16 field_0xbd0;     /* 0xBD0 ? */
    u8 field_0xbd2[0x2]; /* 0xBD2 */
    f32 field_0xbd4;     /* 0xBD4 ? */
    /* size 0xBE0 */
};

#endif
