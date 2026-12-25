#ifndef CEM35_H
#define CEM35_H

#include "cEnemyHuman.h"
#include "cEmBase.h"
#include "main.h"

class cPl;

/* The horse. */
class cEm35 : public cEmBase
{
public:
    enum /* rno1 of r0_move() */
    {
        R1_UMA_WAIT,
        R1_UMA_NORI,       /* its rider gets on */
        R1_UMA_ORI,        /* and off */
        R1_UMA_MOVE,
        R1_UMA_STOP,
        R1_UMA_DM,         /* a blow has hit it */
        R1_UMA_HUTTOBI,    /* it throws its rider off */
        R1_UMA_LONG_TAIKI, /* now and then while it waits */
        R1_UMA_RUN_START
    };
    enum /* umaState: what it does in this frame; its rider looks at it */
    {
        UMA_STATE_WAIT_BEGIN = 0x1, /* these for one frame, when the motion begins */
        UMA_STATE_RUN_BEGIN = 0x2,
        UMA_STATE_NORI_BEGIN = 0x4,
        UMA_STATE_ORI_BEGIN = 0x8,
        UMA_STATE_STOP_BEGIN = 0x10,
        UMA_STATE_DM_BEGIN = 0x20,
        UMA_STATE_RUN_START_BEGIN = 0x40,
        UMA_STATE_HUTTOBI_BEGIN = 0x100,
        UMA_STATE_WAIT = 0x200,
        UMA_STATE_RUN = 0x400,
        UMA_STATE_NORI = 0x800,
        UMA_STATE_ORI = 0x1000,
        UMA_STATE_STOP = 0x2000,
        UMA_STATE_DM = 0x4000,
        UMA_STATE_RUN_START = 0x8000,
        UMA_STATE_SP_ATTACK = 0x10000,
        UMA_STATE_HUTTOBI = 0x20000,
        UMA_STATE_RYUHA_ATTACK = 0x40000,
        UMA_STATE_KEEP_RUN = 0x80000 /* it goes on running */
    };

    virtual void em_hit_ck();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void PartsWorldCalcCore();
    void setUmaKirihanasi();
    void setUmaNori(cPl *);
    void setUmaNoriquick(cPl *);
    void setUmaMove();
    void setUmaOriquick();
    void setUmaOri();
    /* Whether nobody sits on it any more. */
    int ckUmaOri();
    void setUmaSpAttack();
    void setUmaRyuhaAttackStart();
    void setUmaRyuhaAttack();
    u32 *getUmaState();
    /* From the angle from to the angle to, the part rate of the way. */
    f32 ang_mult_late(f32 to, f32 from, f32 rate);
    virtual void Main();
    virtual void r0_move();
    virtual void Dm_ck();
    void em35_r1_move_wait();
    void em35_r1_move_nori();
    void em35_r1_move_ori();
    void em35_r1_move_move();
    void em35_r1_move_stop();
    void em35_r1_move_dm();
    void em35_r1_move_huttobi();
    void em35_r1_move_long_taiki();
    void em35_r1_move_run_start();
    virtual void em_base_seq_move(u32);
    void setHitSe();
    cEm35() : rider(NULL) {}
    virtual ~cEm35() {}

    int dispOff;         /* 0x870: GUESS: its rider was taken out of the picture; nothing reads it */
    cPl *rider;          /* 0x874: who sits on it, NULL = nobody */
    u32 umaState;        /* 0x878: UMA_STATE_... */
    int riding;          /* 0x87C: its rider has got on */
    f32 spAttackRate;    /* 0x880: GUESS: 1.5f while it does its special attack, else 1.0f; nothing reads it */
    f32 ryuhaAttackRate; /* 0x884: GUESS: the same for the other one */
    u8 ryuhaAttackOn;    /* 0x888: its rider wants it, for one frame; the next one too */
    u8 spAttackOn;       /* 0x889 */
    s8 ryuhaTimer;       /* 0x88A: frames since the last setUmaRyuhaAttackStart(), from 120 down */
    u8 moveOn;           /* 0x88B: its rider wants it to run, for one frame */
    f32 runSpeed;        /* 0x88C: 1.0f to 10.0f, falls back by itself */
    u8 posMoved;         /* 0x890: a wall has pushed it back in this frame */
    u8 field_0x891[0xF]; /* 0x891 */
    /* size 0x8A0 */
};

/* The parts of a horse */
enum
{
    UMA_PARTS_ROOT = 1, /* GUESS: which part is which, up to UMA_PARTS_LEG_R */
    UMA_PARTS_HEAD = 2,
    UMA_PARTS_LEG_L = 6,
    UMA_PARTS_LEG_R = 13,
    UMA_PARTS_SEAT = 18 /* its rider sits on it */
};

#endif
