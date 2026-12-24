#ifndef CEM17_H
#define CEM17_H

#include "types.h"
#include "cEm20.h"

class cEnemyHuman;
class cParts;
class cPl;

class cEm17 : public cEm20
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void Search_Target();
    virtual void r0_move();
    virtual void sub_main();
    void em17_r0_init();
    void em23_r0_init();
    void em17_r0_move();
    void em23_r0_move();
    void em17_r1_move_wait();
    void em17_r1_move_move();
    void em17_r1_move_atk();
    void em17_r1_move_go_home();
    void em17_sub_main();
    void em17_r1_move_Denrei_move();
    void em23_r1_move_wait();
    void em23_r1_move_move();
    void em23_r1_move_go_home();
    void em22_r0_init();
    void em22_Search_Target();
    cPl *em22_getTarget_Pl(cEnemyHuman &, f32 &);
    void em22_sub_main();
    void em22_r0_move();
    void em22_r1_move_wait();
    void em22_r1_move_move();
    void em22_r1_move_move2();
    void em22_set_Blink();
    int em22_Check_Player();
    int em22_Check_Kabe();
    void em22_r1_move_atk();
    void em22_set_Explosion();
    void em22_r1_move_atk_2();
    void em22_set_Dokugiri();
    void em22_r1_move_atk_wait();
    cEm17() { setWorkType(0); }
    virtual ~cEm17() {}

    int blink;           /* 0x8C0: its bomb is drawn in the other colour */
    int bombFall;        /* 0x8C4: the bomb falls down */
    u8 bombState;        /* 0x8C8: GUESS: 0 = the bomb does not burn */
    u8 field_0x8c9[0x1]; /* 0x8C9 */
    s16 field_0x8ca;     /* 0x8CA ? */
    int field_0x8cc;     /* 0x8CC */
    u16 field_0x8d0;     /* 0x8D0 */
    u16 field_0x8d2;     /* 0x8D2 ? */
    int field_0x8d4;     /* 0x8D4 */
    int field_0x8d8;     /* 0x8D8 */
    u8 field_0x8dc;      /* 0x8DC */
    u8 field_0x8dd[0x1]; /* 0x8DD */
    u16 field_0x8de;     /* 0x8DE */
    f32 field_0x8e0;     /* 0x8E0 */
    f32 field_0x8e4;     /* 0x8E4 */
    f32 field_0x8e8;     /* 0x8E8 */
    int field_0x8ec;     /* 0x8EC */
    int field_0x8f0;     /* 0x8F0 */
    cParts *field_0x8f4; /* 0x8F4 */
    u8 field_0x8f8[0x8]; /* 0x8F8 */
    f32 field_0x900;     /* 0x900 */
    u8 field_0x904[0xC]; /* 0x904 */
    /* size 0x910 */
};

#endif
