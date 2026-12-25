#ifndef CEM17_H
#define CEM17_H

#include "types.h"
#include "cEm20.h"

class cEnemyHuman;
class cPl;

/* EM_TYPE_HORN: a man with a horn who calls others, or a messenger;
   EM_TYPE_BOMB: one who runs at his target with a bomb or with poison; EM_TYPE_NIGE: one who runs away. */
class cEm17 : public cEm20
{
public:
    enum /* cObj::variant */
    {
        VARIANT_HORN = 0,        /* EM_TYPE_HORN: with the horn, */
        VARIANT_DENREI = 1,      /* and the messenger */
        VARIANT_BOMB_DOKU = 1,   /* EM_TYPE_BOMB: BOMB_KIND; all others have a bomb */
        VARIANT_BOMB_DOKU_PL = 2,
        VARIANT_BOMB_DOKU_STAND = 3
    };
    enum BOMB_STATE
    {
        BOMB_OFF = 0,
        BOMB_BURN = 1, /* its fuse burns */
        BOMB_GO = 2    /* it goes off; the poison spreads */
    };
    enum BOMB_KIND
    {
        BOMB_FIRE = 0,
        BOMB_DOKU = 1,        /* poison */
        BOMB_DOKU_FAST = 2,   /* the same, but it jumps back without waiting: only when the game is hard */
        BOMB_DOKU_PL = 3,     /* it goes only for the player, slowly */
        BOMB_DOKU_STAND = 4   /* it only stands there */
    };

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
    cEm17() { setWorkType(WORK_TYPE_ZAKO); }
    virtual ~cEm17() {}

    int blink;           /* 0x8C0: its bomb is drawn in the other colour */
    int bombFall;        /* 0x8C4: the bomb falls down */
    u8 bombState;        /* 0x8C8: BOMB_STATE */
    u8 field_0x8c9[0x1]; /* 0x8C9: padding */
    s16 bombTime;        /* 0x8CA: frames until its bomb goes off, or until one with poison gives up */
    u32 fuseCnt;         /* 0x8CC: frames in which the fuse has burned */
    u16 hornTime;        /* 0x8D0: frames in which its horn still calls others */
    s16 hornCnt;         /* 0x8D2: frames since it began to blow */
    int isRun;           /* 0x8D4: it has begun to run at its target */
    int kageOn;          /* 0x8D8: it has a shadow */
    u8 bombKind;         /* 0x8DC: BOMB_KIND */
    u8 field_0x8dd[0x1]; /* 0x8DD: padding */
    u16 dmWait;          /* 0x8DE: frames after a blow in which it does not set off its bomb */
    f32 turnRate;        /* 0x8E0: how fast it turns while it runs */
    f32 dokuRange;       /* 0x8E4: how far the poison reaches */
    f32 dokuAng;         /* 0x8E8: how far it has turned while it spreads the poison */
    int dokuTime;        /* 0x8EC: frames in which there is still poison */
    int bombCnt;         /* 0x8F0: frames since it stopped to set off its bomb */
    cPl *targetPl;       /* 0x8F4 */
    u8 field_0x8f8[0x8]; /* 0x8F8: padding */
    VEC dokuPos;         /* 0x900: the middle of the poison */
    /* size 0x910 */
};

#endif
