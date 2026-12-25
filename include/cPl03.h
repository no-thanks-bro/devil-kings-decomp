#ifndef CPL03_H
#define CPL03_H

#include "types.h"
#include "cPl.h"

/* Nobunaga: has a sword in the right hand, a gun in the left and a cloak that attacks too. chaos = the four objects
   that fly around him in special attack 3; drein = the darkness around him in special attack 4. */
class cPl03 : public cPl
{
public:
    /* His motions (the common ones: PL_MOT) */
    enum
    {
        MOT_L2_ATTACK = 120, /* like the light attack, two for each step */
        MOT_L2_ATTACK_BACK = 121,
        MOT_L2_ATTACK_8 = 134,
        MOT_RYUHA2 = 140,
        MOT_RYUHA1 = 150,
        MOT_RYUHA3 = 160,
        MOT_RYUHA3_WAIT = 162, /* waits while the objects of special attack 3 fly around him */
        MOT_RYUHA4 = 170,
        MOT_RYUHA4_END = 171,
        MOT_RYUHA4_RUN = 172, /* 170 to 172 are in none of his motion files: motion 0 is played instead */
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
        WEP_CLOAK = 2,    /* cPl::plWep: the cloak as it hangs most of the time */
        WEP_CLOAK_GUARD,  /* the cloak while he guards or dodges */
        WEP_CLOAK_STYLE,  /* the longer cloak, which hits: shown in special attack 1 and the super combo, hidden in special attack 4 */
        WEP_CHAOS,        /* the first of the objects that fly around him in special attack 3 */
        CHAOS_MAX = 4
    };
    /* chaosState */
    enum
    {
        CHAOS_NONE,
        CHAOS_GATHER, /* each enemy he defeats fills one of them */
        CHAOS_BURST   /* he was hit: the full ones hit the player and his allies */
    };
    /* dreinOn: the darkness of special attack 4 */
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

    u8 chaosEffTimer; /* 0x16F0: this, wepEffTimer, bladeEffTimer, dreinEffTimer: count up and start again at 0; an effect appears every few frames */
    u8 wepEffTimer;   /* 0x16F1 */
    u8 field_0x16f2[0x1]; /* 0x16F2: not used */
    u8 bladeEffTimer; /* 0x16F3 */
    u8 chaosOn;       /* 0x16F4 */
    u8 chaosNum;      /* 0x16F5: how many of them are full */
    u8 chaosState;    /* 0x16F6 */
    u8 chaosWait;     /* 0x16F7: he waits in another way (MOT_RYUHA3_WAIT) */
    int chaosDieCounter; /* 0x16F8: emDieCounter when the special attack started */
    u32 chaosBit;     /* 0x16FC: bit mask, one bit per full one */
    u8 dreinEffTimer; /* 0x1700 */
    u8 dreinOn;       /* 0x1701 */
    u8 dreinStep;     /* 0x1702: 1 = it is on, 2 = its time is up */
    int dreinTime;    /* 0x1704: frames until it ends */
    u8 nextAttack;    /* 0x1708: special attack 0: the button for the next attack was pressed */
    u8 rowStep;       /* 0x1709: index of the attack in the combo, 0 to 7 */
    u8 rowL2;         /* 0x170A: the attack that is asked for is one with the gun */
    s16 eventTime;    /* 0x170C: frame of the cutscene EVENT_FILE_END */
    /* size 0x1710 */
};

#endif
