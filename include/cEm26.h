#ifndef CEM26_H
#define CEM26_H

#include "types.h"
#include "cEmBase.h"
#include "vec.h"

class cEm26 : public cEmBase
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void r0_move();
    void Em26_r1_move_wait();
    void Em26_r1_move_move();
    void Em26_r1_move_atk();
    void Em26_r1_move_ukagai_l();
    void Em26_r1_move_atk_dash();
    int check_Kabe();
    int Side_ck(MTX, f32 *);
    virtual void R0_damage_base(); /* return type ? */
    void em26_r1_dm_damage();
    void em26_r1_dm_dead();
    void dash_atk_set();
    void Em26_r1_move_move2();
    virtual void Search_Target();
    virtual void check_Seq_Original(u32, u32);
    inline cEm26(); /* inline, not written yet */
    virtual ~cEm26() {}

    f32 field_0x870;     /* 0x870 */
    u8 field_0x874[0xC]; /* 0x874 */
    f32 field_0x880;     /* 0x880 ? */
    u8 field_0x884;      /* 0x884 ? */
    u8 field_0x885[0x3]; /* 0x885 */
    int field_0x888;     /* 0x888 ? */
    u8 field_0x88c;      /* 0x88C */
    u8 field_0x88d[0x3]; /* 0x88D */
    /* size 0x890 */
};

#endif
