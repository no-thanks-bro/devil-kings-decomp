#ifndef CPL08_H
#define CPL08_H

#include "types.h"
#include "cPl.h"

class cPl08 : public cPl
{
public:
    enum /* bareHand */
    {
        BARE_HAND_OFF = 0,
        BARE_HAND_ON = 1,    /* after special attack 1, for a while */
        BARE_HAND_ALWAYS = 2 /* because of an item that she wears */
    };
    enum /* cPl::ckPlFlagBits */
    {
        CK_SP_COMBO = 0x40 /* the super combo is running; nothing asks for it */
    };
    enum /* wepEffStep: which effect of the sequence is active on the weapon */
    {
        WEP_EFF_NONE = 0,
        WEP_EFF_R = 1,
        WEP_EFF_L = 2
    };
    enum /* the motions without the weapon */
    {
        MOT_BARE_WAIT = 141,
        MOT_BARE_RUN = 142,
        MOT_BARE_JUMP_U = 144,
        MOT_BARE_JUMP_D = 145
    };

    cPl08();
    virtual ~cPl08();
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
    void sude_end_check();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    virtual void r1_Attack_ryuha4();
    virtual void r1_Attack_ryuha5();
    virtual void r1_spCombo();
    void r1_Attack_forget();
    virtual void plCk();
    virtual int cPl08_Keyck_ryuha1_0();
    virtual void jumpRateSet()
    {
        if (bareHand) {
            speedY = 290.0f * 0.01f;
            gravity = 0.14f;
        } else {
            speedY = jumpSpeed;
            gravity = gravityDef;
        }
    }
    virtual int plJumpMotCk()
    {
        int no = motion.motion[MOTION_HALF_0].motionNo;
        if (bareHand)
            return no != MOT_BARE_JUMP_U;
        int ret = 1;
        if (no == PL_MOT_JUMP_U || no == PL_MOT_JUMP_D)
            ret = 0;
        return ret;
    }
    virtual int get_jumpD_motNo() { return bareHand ? MOT_BARE_JUMP_D : PL_MOT_JUMP_D; }
    virtual int get_jumpU_motNo() { return bareHand ? MOT_BARE_JUMP_U : PL_MOT_JUMP_U; }
    virtual int get_run_motNo() { return bareHand ? MOT_BARE_RUN : PL_MOT_RUN; }
    virtual int get_wait_motNo() { return bareHand ? MOT_BARE_WAIT : PL_MOT_WAIT; }

    u8 frameCnt;          /* 0x16F0: counts the frames, up to 99 */
    u8 throwNum;          /* 0x16F1: how often the motion of special attack 5 has been played */
    u8 throwSeCnt;        /* 0x16F2: every third snowman makes a sound */
    u8 bareHand;          /* 0x16F3: BARE_HAND_... */
    int bareHandCount;    /* 0x16F4: frames until she takes the hammer out again */
    u8 field_0x16f8[0x4]; /* 0x16F8: not used */
    int wepEffStep;       /* 0x16FC: WEP_EFF_... */
    u8 wep1On;            /* 0x1700: the snowman on the left hand (plWep[1]) is shown */
    u8 wep0Off;           /* 0x1701: she is putting the hammer away */
    u8 runSeOn;           /* 0x1702: the sound at the start of running was made */
    /* size 0x1710 */
};

#endif
