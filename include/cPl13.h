#ifndef CPL13_H
#define CPL13_H

#include "types.h"
#include "cPl.h"

class cPl13 : public cPl
{
public:
    enum /* ckPlFlagBits */
    {
        /* The modes: special attacks 0 to 3 each start one that lasts for a while (the banner of the general: swift
           as the wind, silent as the forest, fierce as fire, firm as the mountain) */
        CK_MODE_WIND = 0x1,
        CK_MODE_FOREST = 0x2,
        CK_MODE_FIRE = 0x4,
        CK_MODE_MOUNTAIN = 0x8,
        CK_MODE = 0xF,
        CK_FOREST_START = 0x10,       /* the mode has started in this frame */
        CK_MOUNTAIN_EFF = 0x20,
        CK_MOUNTAIN_WEP_EFF = 0x40,
        CK_WIND_EFF = 0x80,
        CK_FIRE_READY = 0x100,        /* the weapon of the mode is ready to shoot */
        CK_FIRE_SHOT = 0x200,         /* the weapon shoots in this frame */
        CK_WEP_EFF = 0x400,           /* the effect of the weapon */
        CK_WEP_EFF_EVENT = 0x800,     /* the same in a cutscene */
        CK_MOUNTAIN_ATTACK = 0x1000   /* enemies near the player are hurt */
    };
    enum /* plWep */
    {
        WEP_MODE = 2,   /* changes its shape with the mode */
        WEP_SP = 3,     /* for the super combo; one that the AI plays has none */
        WEP_SHIELD = 4, /* the shields of the forest */
        SHIELD_MAX = 4
    };

    cPl13();
    virtual ~cPl13();
    virtual void CreateWeapon();
    virtual void plCk();
    virtual void seqFreeChk(u32 seq);
    void AttrWepEffSet(u32 flag);
    void AttrWepEffDel(u32 flag);
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_l2Attack();
    virtual int cPl13_Keyck_l2Attack_0();
    virtual void r1_l2AttackBack();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump();
    virtual void r1_Attack_ryuha0();
    virtual void r1_Attack_ryuha1();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    virtual void r1_Attack_ryuha9();
    virtual void r1_spCombo();
    virtual int get_run_motNo();
    virtual int plRyuhaOkCk(u8 no);
    u8 get_mode_step() { return mode_step; }

    u8 mode_step;            /* 0x16F0: level of the mode: 2 in the wind and the forest, 0 in the others and without a mode */
    s8 windEffTimer;         /* 0x16F1 */
    s16 modeTime;            /* 0x16F2: frames until the mode ends */
    s8 mountainEffTimer;     /* 0x16F4 */
    s8 mountainWepEffTimer;  /* 0x16F5 */
    s8 windSeTimer;          /* 0x16F6: frames until the sound is played again while the player runs */
    s8 runSeTimer;           /* 0x16F7 */
    /* size 0x1700 */
};

#endif
