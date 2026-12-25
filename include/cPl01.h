#ifndef CPL01_H
#define CPL01_H

#include "types.h"
#include "cPl.h"

/* The bit of a sequence that shows or hides the swords and their sheaths */
enum
{
    SEQ_WEP_CHANGE = 0x80000000
};

/* Masamune: usually fights with one of his six swords, for a limited time with all six ("roku"). */
class cPl01 : public cPl
{
public:
    /* His motions (the common ones: PL_MOT) */
    enum
    {
        MOT_L_ATTACK_JUMP = 50, /* three of them */
        MOT_RYUHA0 = 130,
        MOT_RYUHA4 = 140,
        MOT_RYUHA4_TAME = 141,
        MOT_RYUHA4_SHOT = 142,
        MOT_RYUHA4_BEAM = 143,
        MOT_RYUHA4_END = 144,
        MOT_ROKU = 150, /* draws all six swords or puts them away; only in the motion file for the AI, for the player motion 0 is played instead */
        MOT_ROKU_WAIT = 151,
        MOT_ROKU_RUN = 152,
        MOT_ROKU_JUMP_U0 = 153,
        MOT_ROKU_JUMP_U = 154,
        MOT_ROKU_JUMP_D = 155,
        MOT_ROKU_JUMP_LAND = 156,
        MOT_ROKU_RENDA = 157,   /* the combo with six swords: its start; then the attacks, each with its way back */
        MOT_ROKU_RENDA_R = 158,
        MOT_ROKU_RENDA_R_END = 159,
        MOT_ROKU_RENDA_L = 160,
        MOT_ROKU_RENDA_L_END = 161,
        MOT_ROKU_L_ATTACK = 162,
        MOT_ROKU_L_ATTACK_BACK = 163,
        MOT_RYUHA1 = 180,
        MOT_RYUHA1_UP = 181,
        MOT_RYUHA1_END = 184,
        MOT_RYUHA2 = 190,
        MOT_L2_ATTACK = 200,
        MOT_L2_ATTACK_BACK = 201,
        MOT_L2_ATTACK_4 = 206,
        MOT_L2_ATTACK_7 = 212,
        MOT_L2_ATTACK_8 = 214
    };
    enum /* the joints that only he has: one for each sword and sheath that is not in a hand */
    {
        PARTS_ROKU_R = 21, /* the swords 2 and 4 */
        PARTS_ROKU_R_2 = 22,
        PARTS_ROKU_L = 23, /* the swords 3 and 5 */
        PARTS_ROKU_L_2 = 24,
        PARTS_SAYA = 25,
        PARTS_SAYA_2 = 26
    };
    enum /* cPl::ckPlFlagBits */
    {
        CK_BEAM = 0x2,            /* he charges up for the beam, or shoots it */
        CK_ROKU = 0x4,            /* he has all six swords in his hands */
        CK_WEP_EFF = 0x8,         /* the effect of the weapon is on */
        CK_WEP1_EFF = 0x10,       /* the same for each of the six swords of the weapon 1, six bits */
        CK_WEP_EFF_EVENT = 0x1000 /* the effect of the weapon in a cutscene */
    };
    enum
    {
        /* plWep: the swords of the right hand have even numbers */
        ROKU_WEP_NUM = 6,
        WEP_SAYA = 6, /* the sheaths, one for three swords: on each side an empty one, then on each side one with its swords in it */
        SAYA_NUM = 4
    };

    cPl01();
    virtual ~cPl01();
    virtual void CreateWeapon();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void plCk();
    void AttrWepEffSet(u32 flag);
    void AttrWepEffDel(u32 flag);
    void roku_check();
    void sp_eff_del();
    virtual void seqFreeChk(u32 seq);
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
    virtual void r1_Attack_ryuha4();
    virtual void r1_Attack_ryuha9();
    virtual void r1_spCombo();
    void spEnd();
    virtual void setDefaultWepAttack(u8 no);
    void setWepEffFlagSet(u8 on);
    void roku_end_set();
    virtual int cPl01_Keyck_ryuha1_0();
    virtual int cPl01_Keyck_ryuha1_1();
    virtual int cPl01_Keyck_ryuha1_2();
    virtual int cPl01_Keyck_ryuha1_3();
    virtual int cPl01_Keyck_ryuha3_0();
    virtual int cPl01_Keyck_ryuha4_0();
    virtual void jumpRateSet()
    {
        if (ck_PlFlag(CK_ROKU) == 1) {
            speedY = 3.0f;
            gravity = 0.14f;
        } else {
            speedY = jumpSpeed;
            gravity = gravityDef;
        }
    }
    virtual int plJumpMotCk()
    {
        int motionNo = motion.motion[MOTION_HALF_0].motionNo;
        if (ck_PlFlag(CK_ROKU) == 1) {
            if (motionNo != MOT_ROKU_JUMP_U && motionNo != MOT_ROKU_JUMP_D)
                return 1;
            return 0;
        } else {
            if (motionNo != PL_MOT_JUMP_U && motionNo != PL_MOT_JUMP_D)
                return 1;
            return 0;
        }
    }
    virtual int get_jumpLand_motNo() { return ck_PlFlag(CK_ROKU) == 1 ? MOT_ROKU_JUMP_LAND : PL_MOT_JUMP_LAND; }
    virtual int get_jumpD_motNo() { return ck_PlFlag(CK_ROKU) == 1 ? MOT_ROKU_JUMP_D : PL_MOT_JUMP_D; }
    virtual int get_jumpU_motNo() { return ck_PlFlag(CK_ROKU) == 1 ? MOT_ROKU_JUMP_U : PL_MOT_JUMP_U; }
    virtual int get_jumpU0_motNo() { return ck_PlFlag(CK_ROKU) == 1 ? MOT_ROKU_JUMP_U0 : PL_MOT_JUMP_U0; }
    virtual int get_run_motNo() { return ck_PlFlag(CK_ROKU) == 1 ? MOT_ROKU_RUN : PL_MOT_RUN; }
    virtual int get_wait_motNo() { return ck_PlFlag(CK_ROKU) == 1 ? MOT_ROKU_WAIT : PL_MOT_WAIT; }

    s16 rokuTime;         /* 0x16F0: frames until he puts five of the six swords away again */
    s16 tameTime;         /* 0x16F2: for how many frames the button of special attack 4 was held */
    s8 keyOff;            /* 0x16F4: the button of special attack 1 or 4 was let go, or 4 is fully charged */
    s8 tameLevel;         /* 0x16F5: strength of the beam, 0 to 2 */
    s16 rendaNum;         /* 0x16F6: how often the button was pressed during this attack */
    s16 rendaCount;       /* 0x16F8: number of attacks in the combo with six swords, minus 1 */
    s16 rokuWaitEffTimer;  /* 0x16FA: frames until the next effects at the six swords while he waits */
    s16 rokuEffTimer;      /* 0x16FC: frames until the next effect at his body while he has all six swords */
    f32 beamLength;       /* 0x1700: special attack 4: distance to the first wall, from 10 to 320 */
    u8 jumpHit;           /* 0x1704: a light attack in the air has hit: the next one can follow at once; nothing sets it back */
    /* size 0x1710 */
};

#endif
