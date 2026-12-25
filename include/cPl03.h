#ifndef CPL03_H
#define CPL03_H

#include "types.h"
#include "cPl.h"

/* The one with a sword in the right hand, a gun in the left and a cloak that strikes too (WEP_CLOAK).
   chaos = the four things that fly around him in the style 3; drein = the darkness around him in the style 4. */
class cPl03 : public cPl
{
public:
    /* His motions (the common ones: PL_MOT) */
    enum
    {
        MOT_L2_ATTACK = 120, /* like the light attack two for each step */
        MOT_L2_ATTACK_BACK = 121,
        MOT_L2_ATTACK_8 = 134,
        MOT_RYUHA2 = 140,
        MOT_RYUHA1 = 150,
        MOT_RYUHA3 = 160,
        MOT_RYUHA3_WAIT = 162, /* the things of the style 3 fly around him */
        MOT_RYUHA4 = 170,
        MOT_RYUHA4_END = 171,
        MOT_RYUHA4_RUN = 172,
        MOT_RYUHA5 = 180,
        MOT_RYUHA5_JUMP = 181,
        MOT_L_ATTACK_JUMP = 190,
        MOT_L_ATTACK_JUMP_2 = 191,
        MOT_L_ATTACK_JUMP_3 = 192,
        MOT_H_ATTACK_JUMP = 200,
        MOT_H_ATTACK_JUMP_LOOP = 201,
        MOT_H_ATTACK_JUMP_LAND = 202
    };
    enum
    {
        WEP_CLOAK = 2,    /* cPl::plWep: the cloak as it hangs mostly */
        WEP_CLOAK_GUARD,  /* its form in a guard */
        WEP_CLOAK_STYLE,  /* the longer one of style 1 and of the super combo, which strikes */
        WEP_CHAOS,        /* the first of the things that fly around him in style 3 */
        CHAOS_MAX = 4
    };
    /* chaosState */
    enum
    {
        CHAOS_NONE,
        CHAOS_GATHER, /* each enemy he beats fills one of them */
        CHAOS_BURST   /* a blow has hit him: the full ones hit back */
    };
    /* dreinOn: the darkness of the style 4 */
    enum
    {
        DREIN_NONE,
        DREIN_START,
        DREIN_ON
    };

    cPl03();
    virtual ~cPl03();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_l2Attack();
    virtual void r1_l2AttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump();
    virtual void r1_Attack_ryuha0();
    virtual void r1_Attack_ryuha1();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    void chaos_end_check();
    virtual void r1_Attack_ryuha4();
    void drein_end_check();
    virtual void r1_Attack_ryuha5();
    virtual void r1_spCombo();
    virtual void setDefaultWepAttack(u8 no);
    virtual void plCk();
    virtual void seqFreeChk(u32 seq);
    virtual int cPl03_Keyck_ryuha0_0();
    virtual int cPl03_Keyck_ryuha0_1();
    int cPl03_Keyck_ryuha3_0();
    virtual int get_run_motNo() { return dreinOn ? MOT_RYUHA4_RUN : PL_MOT_RUN; }
    virtual int get_wait_motNo() { return chaosWait ? MOT_RYUHA3_WAIT : PL_MOT_WAIT; }

    u8 chaosEffTime;  /* 0x16F0: this, wepEffTime, bladeEffTime, dreinEffTime: frames until an effect comes again */
    u8 wepEffTime;    /* 0x16F1 */
    u8 field_0x16f2[0x1]; /* 0x16F2: not used */
    u8 bladeEffTime;  /* 0x16F3 */
    u8 chaosOn;       /* 0x16F4 */
    u8 chaosNum;      /* 0x16F5: so many of them are full */
    u8 chaosState;    /* 0x16F6 */
    u8 chaosWait;     /* 0x16F7: he waits in another way (MOT_RYUHA3_WAIT) */
    int chaosDieCounter; /* 0x16F8: emDieCounter when the style began */
    u32 chaosBit;     /* 0x16FC: which of them are full */
    u8 dreinEffTime;  /* 0x1700 */
    u8 dreinOn;       /* 0x1701 */
    u8 dreinStep;     /* 0x1702: 1 = it lasts, 2 = its time is over */
    int dreinTime;    /* 0x1704: frames until it ends */
    u8 nextAttack;    /* 0x1708: style 0: the button for the next blow was hit */
    u8 rowStep;       /* 0x1709: and which blow it is */
    u8 rowL2;         /* 0x170A: one of the second attack */
    s16 eventTime;    /* 0x170C: frames of the scene EVENT_FILE_END */
    /* size 0x1710 */
};

#endif
