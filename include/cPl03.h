#ifndef CPL03_H
#define CPL03_H

#include "types.h"
#include "cPl.h"

class cPl03 : public cPl
{
public:
    enum
    {
        WEP_NAGINATA = 2, /* GUESS: cPl::plWep: the long weapon as he holds it mostly */
        WEP_GUARD,        /* the same in a guard */
        WEP_STYLE,        /* the same in style 1 and in the super combo */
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
    /* dreinOn */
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
    virtual void r1_hAttackJump(); /* return type ? */
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual void r1_Attack_ryuha1(); /* return type ? */
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    void chaos_end_check();
    virtual void r1_Attack_ryuha4(); /* return type ? */
    void drein_end_check();
    virtual void r1_Attack_ryuha5(); /* return type ? */
    virtual void r1_spCombo();
    virtual void setDefaultWepAttack(u8);
    virtual void plCk();
    virtual void seqFreeChk(u32);
    virtual int cPl03_Keyck_ryuha0_0();
    virtual int cPl03_Keyck_ryuha0_1();
    int cPl03_Keyck_ryuha3_0();
    virtual int get_run_motNo() { return dreinOn ? 172 : 1; }
    virtual int get_wait_motNo() { return chaosWait ? 162 : 0; }

    u8 chaosEffTime;  /* 0x16F0: this, wepEffTime, bladeEffTime, dreinEffTime: frames until an effect comes again */
    u8 wepEffTime;    /* 0x16F1 */
    u8 field_0x16f2[0x1]; /* 0x16F2: not used by any function */
    u8 bladeEffTime;  /* 0x16F3 */
    u8 chaosOn;       /* 0x16F4 */
    u8 chaosNum;      /* 0x16F5: so many of them are full */
    u8 chaosState;    /* 0x16F6 */
    u8 chaosWait;     /* 0x16F7: he waits in another way */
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
    u8 field_0x170e[0x2]; /* 0x170E: not used by any function */
    /* size 0x1710 */
};

#endif
