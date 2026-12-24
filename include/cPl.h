#ifndef CPL_H
#define CPL_H

#include "cEnemyHuman.h"

/* The numbers of the players that the rooms ask for. */
enum PL_ID
{
    PL_ID_SNOW = 2, /* GUESS: has places of its own in the snow */
    PL_ID_MAX = 16
};

/* cPl::plStatus */
enum PL_STATUS
{
    PL_STATUS_RYUHA = 0x8000,
    PL_STATUS_SP_COMBO = 0x10000 /* GUESS */
};

/* cPl::plFlag */
enum PL_FLAG
{
    PLFLG_UMA = 0x80 /* GUESS: sits on a horse */
};

struct EMPL_ACTION;

/* The player. */
class cPl : public cEnemyHuman
{
public:
    enum ATTACK_POS_SCALE_TYPE
    {
        ATTACK_POS_SCALE_TYPE_0
    };

    virtual ~cPl();
    void plCameraReq(u32 no, u8 kind);
    void setNowAct(u32 no, EMPL_ACTION **tbl);
    void plRevival();
    void addComboCounter(u32 num, u32 kind, u32 basaraUp);
    u32 get_addComboCounter();
    void hpAddDarkWepHit(int add);

    u32 plStatus;       /* 0x7B0: PL_STATUS */
    u8 field_0x7b4[0x4];
    u32 plFlag;         /* 0x7B8 */
    u8 field_0x7bc[0xD68];
    u32 comboCounter;   /* 0x1524 */
    u8 field_0x1528[0x10];
    u32 emDieCounter;   /* 0x1538: how many enemies the player has beaten */
    u32 preEmDieCounter; /* 0x153C: the same in the last frame */
    u8 field_0x1540[0x146];
    s8 atkTblNo;        /* 0x1686: which list of attacks it uses */
    u8 field_0x1687[0x5];
    EMPL_ACTION **atkTbl[4]; /* 0x168C: GUESS: how many there are */
};

#endif
