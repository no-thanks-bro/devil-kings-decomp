#ifndef CEM24_H
#define CEM24_H

#include "types.h"
#include "cEmBase.h"

class ATK_CK_WORK;
class cParts;

class cEm24 : public cEmBase
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void em_Yarare_set(); /* return type ? */
    virtual void r0_move();
    virtual void sub_main();
    void Em24_r1_move_move();
    void Em24_r1_move_houkou_tenkan();
    void Em24_r1_move_kama_dashi();
    void Em24_r1_move_kama_shimai();
    void Em24_r1_move_atk();
    void ashi_atk_set(f32 *, u8);
    void kama_atk_set();
    virtual void em_r1_dm_down(); /* return type ? */
    void little_Explosion(f32 *);
    void Explosion(u32, f32 *, ATK_CK_WORK &);
    int bomb_atk_set();
    int arrow_atk_set();
    virtual void Search_Target();
    virtual void hit_mark_eff_call();
    virtual void em_base_seq_move(u32); /* return type ? */
    inline cEm24(); /* inline, not written yet */
    virtual ~cEm24() {}

    int field_0x870;     /* 0x870 */
    int field_0x874;     /* 0x874 */
    int field_0x878;     /* 0x878 ? */
    int field_0x87c;     /* 0x87C ? */
    u8 field_0x880;      /* 0x880 ? */
    u8 field_0x881;      /* 0x881 ? */
    u8 field_0x882;      /* 0x882 */
    u8 field_0x883;      /* 0x883 */
    u8 field_0x884;      /* 0x884 */
    u8 field_0x885[0x1]; /* 0x885 */
    u8 field_0x886;      /* 0x886 */
    u8 field_0x887;      /* 0x887 */
    u8 field_0x888;      /* 0x888 */
    s8 field_0x889;      /* 0x889 ? */
    s8 field_0x88a;      /* 0x88A ? */
    u8 field_0x88b[0x1]; /* 0x88B */
    s16 field_0x88c;     /* 0x88C ? */
    u8 field_0x88e[0x2]; /* 0x88E */
    int field_0x890;     /* 0x890 */
    cParts *field_0x894; /* 0x894 */
    u8 field_0x898[0x8]; /* 0x898 */
    f32 field_0x8a0;     /* 0x8A0 */
    u8 field_0x8a4[0xC]; /* 0x8A4 */
    int field_0x8b0;     /* 0x8B0 */
    u8 field_0x8b4[0xC]; /* 0x8B4 */
    /* size 0x8C0 */
};

extern u8 Em24_Bomb_type_tbl[0x10]; /* 0x2A8DC0 ? */
extern u8 Em24_TargetPos_0[0x80]; /* 0x2A8DD0 ? */
extern u8 Em24_TargetPos_1[0x80]; /* 0x2A8E50 ? */
extern u8 Em24_TargetPos_2[0xA0]; /* 0x2A8ED0 ? */
extern u8 Em24_CenterPos[0x30]; /* 0x2A8F70 ? */

#endif
