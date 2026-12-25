#ifndef CEMBASE_H
#define CEMBASE_H

#include "types.h"
#include "Damage.h"
#include "cEnemyHuman.h"
#include "main.h"

class cEmWep;
class cEnemy;

class cEmBase : public cEnemyHuman
{
public:
    enum
    {
        SHIELD_NONE = -1,   /* shieldLife */
        DIE_ALPHA_STEP = 16 /* alpha that a dead enemy loses per frame */
    };
    enum /* rno0 */
    {
        R0_INIT = 0,
        R0_MOVE = 1,
        R0_DAMAGE = 3
    };
    enum /* rno1 of r0_move() */
    {
        R1_WAIT00,       /* stands; a general charges up here (EMBASEFLG_ATK_UP) */
        R1_WAIT01,       /* stands */
        R1_MOVE,         /* walks to movePos */
        R1_MOVE2,        /* walks straight ahead until the motion ends; most classes do something else in it */
        R1_UKAGAI_L,     /* circles around its target, waiting for a chance */
        R1_UKAGAI_R,
        R1_B_ATK01,      /* the strong attacks */
        R1_B_ATK02,
        R1_B_ATK03,
        R1_B_ATK04,
        R1_S_ATK01,      /* the weak attacks */
        R1_S_ATK02,
        R1_S_ATK03,
        R1_S_ATK04,
        R1_ATK_DASH,     /* runs at its target and attacks */
        R1_JUMP_UP,
        R1_JUMP_TOP,
        R1_JUMP_DOWN,
        R1_JUMP_GROUND,
        R1_JUMP_ATK_UP,
        R1_JUMP_ATK_DOWN,
        R1_JUMP_ATK_GROUND,
        R1_GUARD = 23,
        R1_NIGE = 25     /* runs away in panic */
    };
    enum /* rno1 of R0_damage_base() */
    {
        R1_DM_BACK,             /* staggers from a hit in the back */
        R1_DM_HIKIYOSE,         /* is pulled towards the attacker */
        R1_DM_NOKE,             /* staggers */
        R1_DM_NOKE_BIG,         /* staggers from a heavy hit */
        R1_DM_NOKE_BIG_YOROKE,  /* the same, but keeps staggering for a while */
        R1_DM_DOWN,             /* collapses on the spot */
        R1_DM_DOWN_UTU,         /* lies face down */
        R1_DM_DOWN_AO,          /* lies face up */
        R1_DM_HUTTOBI,          /* is knocked away */
        R1_DM_KAITEN_HUTTOBI,   /* the same, spinning */
        R1_DM_HUTTOBI_S,        /* only the end of the flight; nothing sets it */
        R1_DM_DOWN_UTU_OKI = 12, /* gets up */
        R1_DM_DOWN_AO_OKI,
        R1_DM_PIYO,             /* is stunned */
        R1_DM_TATAKITUKE,       /* hits the ground on its back; nothing sets it */
        R1_DM_KABE_DOWN,        /* slides down a wall that it was knocked against */
        R1_DM_HAJIKI_L,         /* its guard holds; nothing sets this one, */
        R1_DM_HAJIKI_R,         /* always this one; a general can counterattack */
        R1_DM_HAJIKARE,         /* its guard is broken */
        R1_DM_UKI_UTU_START,    /* is launched into the air, face down */
        R1_DM_UKI_AO_START,     /* is launched into the air, face up */
        R1_DM_UKI_AO_LOOP,      /* is hit again in the air */
        R1_DM_UKI_UTU_LOOP,
        R1_DM_UKI_AO_LOOP_KAITEN, /* is launched from the ground, spinning */
        R1_DM_HIZA_TUKI_START,  /* falls to its knees */
        R1_DM_HIZA_TUKI_END,    /* kneels and stands up */
        R1_DM_SIRI_MOTI_START,  /* falls on its bottom */
        R1_DM_SIRI_MOTI_END,    /* sits and stands up */
        R1_DM_MEGUMI,           /* spins and fades out */
        R1_DM_KUSI,             /* is impaled and hangs there for a while */
        R1_DM_YUKIDAMA,         /* sticks to a snowball (onMatObj) */
        R1_DM_SUITORI,          /* is held by an enemy who drains its health */
        R1_DM_HIKIYOSE2         /* stumbles towards the attacker */
    };
    enum EM_ATK_TYPE
    {
        EM_ATK_TYPE_B = 19, /* the strong attacks */
        EM_ATK_TYPE_S = 20, /* the weak attacks */
        EM_ATK_TYPE_DASH = 21,
        EM_ATK_TYPE_HAMMER = 22,   /* attacks so heavy that the ground shakes */
        EM_ATK_TYPE_TOSSHIN = 23,  /* charges at its target */
        EM_ATK_NO_MAX = 4 /* attacks in a combo */
    };
    enum /* emBaseFlgDm: its reaction to a hit in R0_damage_base(), for one frame */
    {
        DMFLG_KNEEL = 0x2000,        /* falls to its knees */
        DMFLG_KUSI = 0x4000,         /* is impaled */
        DMFLG_LIE_UTU = 0x8000,      /* has come to rest face down */
        DMFLG_LIE_AO = 0x10000,      /* has come to rest face up */
        DMFLG_SIT = 0x1000,          /* falls on its bottom */
        DMFLG_SIT_WAIT = 0x20000,    /* sits, before it begins to stand up */
        DMFLG_KNEEL_WAIT = 0x40000,  /* kneels, before it begins to stand up */
        DMFLG_AIR_UTU = 0x80000,     /* in the air face down */
        DMFLG_LIE = 0x100000,        /* lies still after a fall, only few attacks have an effect */
        DMFLG_OKI = 0x200000,        /* gets up from the ground */
        DMFLG_PIYO = 0x400000,       /* is stunned */
        DMFLG_800000 = 0x800000,     /* nothing sets it */
        DMFLG_HUTTOBI = 0x1000000,   /* is knocked away */
        DMFLG_AIR_AO = 0x2000000,    /* in the air face up */
        DMFLG_AIR = DMFLG_AIR_UTU | DMFLG_AIR_AO, /* in the air */
        DMFLG_DOWN_UTU = 0x10000000, /* has just hit the ground, face down */
        DMFLG_DOWN_AO = 0x20000000,  /* has just hit the ground, face up */
        DMFLG_DOWN = DMFLG_DOWN_UTU | DMFLG_DOWN_AO,
        DMFLG_COLLAPSE = 0x40000000, /* collapses on the spot, or slides down a wall */
        DMFLG_LOW = 0x80000000,      /* staggers, kneels or sits, but does not fall */
        DMFLG_NO_STAND = DMFLG_AIR | DMFLG_LIE | DMFLG_DOWN, /* any of these: not on its feet */
        /* any of these: basaraUpTime is paused */
        DMFLG_BASARA_UP_STOP = DMFLG_NO_STAND | DMFLG_SIT_WAIT | DMFLG_KNEEL_WAIT | DMFLG_PIYO,
        /* any of these: basaraUpKeizokuTime continues */
        DMFLG_BASARA_UP_KEIZOKU = DMFLG_AIR | DMFLG_DOWN | DMFLG_HUTTOBI | DMFLG_PIYO
    };
    enum /* shinobi_type */
    {
        SHINOBI_TYPE_NORMAL = 0,
        SHINOBI_TYPE_FLY = 1,    /* can fly */
        SHINOBI_TYPE_NO_HIDE = 2 /* cannot fly and does not vanish in smoke */
    };
    enum /* demonType */
    {
        DEMON_TYPE_WING = 1, /* a ninja with wings */
        DEMON_TYPE_AKE = 2,  /* a general of Akechi with EM_TYPE_BUSYOU_14 or 15; never tested */
        DEMON_TYPE_KAMA = 3 /* can charge at its target while spinning */
    };
    enum /* voiceNo */
    {
        VOICE_NO_ZAKO_1 = 60, /* the soldiers have one of three voices */
        VOICE_NO_ZAKO_2 = 80,
        VOICE_NO_ZAKO_3 = 100,
        VOICE_NO_SHINOBI = 120,
        VOICE_NO_FRIEND = 140,  /* all allies */
        VOICE_NO_LARGE_1 = 160, /* EM_TYPE_IWA and EM_TYPE_HAMMER */
        VOICE_NO_LARGE_2 = 180, /* EM_TYPE_TOSSHIN and EM_TYPE_FIRE */
        VOICE_NO_COMMON = 0xDC /* named enemies: VOICE_NAME_... */
    };
    enum /* shared by all, in the same sound bank */
    {
        VOICE_NIGE = 0x32,  /* runs away in panic; 5 variants */
        VOICE_WAIT = 0x37,  /* a soldier talks while waiting; 3 */
        VOICE_KAKARE = 0xC5 /* a general orders his men to attack; 4 */
    };
    enum /* the voices of a soldier, relative to voiceNo */
    {
        VOICE_DM_WEAK = 0, /* a light hit; 3 variants */
        VOICE_DM = 3,      /* any other hit; 2 */
        VOICE_DM_HUTTOBI = 5,
        VOICE_DIE = 6,
        VOICE_DIE_BIG = 9, /* a different one for EM_TYPE_IWA and EM_TYPE_HAMMER */
        VOICE_S_ATK = 7,   /* 3 variants */
        VOICE_B_ATK = 10,  /* 2 */
        VOICE_GUARD = 12,
        VOICE_HAJIKARE = 13,
        VOICE_DASH_ATK = 14,
        VOICE_JUMP_ATK = 15
    };
    enum /* the voices of the named enemies */
    {
        VOICE_NAME_DM_WEAK = VOICE_NO_COMMON, /* 6 variants */
        VOICE_NAME_DM = 0xE2,         /* 4 */
        VOICE_NAME_DM_HUTTOBI = 0xE6, /* 2 */
        VOICE_NAME_DIE = 0xE8,        /* 5 */
        VOICE_NAME_S_ATK = 0xED, /* 5 variants */
        VOICE_NAME_B_ATK = 0xF2, /* 4 */
        VOICE_NAME_GUARD = 0xF6,
        VOICE_NAME_HAJIKARE = 0xF7,
        VOICE_NAME_DASH_ATK = 0xF8,
        VOICE_NAME_JUMP_ATK = 0xF9
    };
    enum /* em2_flag */
    {
        EM2_FLAG_NORIDE = 0x1, /* slides down a slope */
        EM2_FLAG_HIDE = 0x2    /* has vanished in a cloud of smoke (cEm06) */
    };

    virtual void Main();
    virtual void Release();
    void em_base_initialize();
    void em_base_init();
    void em_base_wep_init();
    /* Returns the ATK_CK_WORK::ATK_SE of its weapon. */
    u8 em_check_WepType_SE();
    virtual void r0_move();
    /* Returns whether it is a general; all has no effect. */
    int busyouCk(u32 all);
    void piyo_stop();
    /* Handles a hit while it guards; returns whether it was guarded. */
    int guard_move();
    /* Processes a received hit: health, sound, effects, combo and the next state. */
    virtual void Dm_ck();
    /* Increases the damage according to the equipment of the player. */
    void Pl_Item_Kouka(int &damage);
    /* Sets jumpMove for a jump to that position; 0 = it is too far away or too high. */
    int set_moveXZ_jumping(f32 *from, f32 *to);
    void set_moveXZ_jumping_Direct(f32 *out, f32 *move);
    void moveXZ_jumping();
    void moveY_jumpU();
    /* Returns whether it has passed the top of the jump; it stops at a ceiling. */
    int moveY_jumpU_sub();
    /* Returns whether it has reached the ground. */
    int moveY_jumpD_sub();
    /* Slides it down poly, a slope that is too steep to stand on. */
    void em_moveY_noride_proc(u32 *poly);
    /* Updates its height while it is not jumping. */
    void em_pos_setY();
    /* As getPosY(), but also returns the normal of the ground. */
    f32 getPosY_2(u32 kind, f32 *normal);
    virtual void kageDispSet(u8);
    /* Plays the sound of the received hit. */
    void hit_se_call();
    /* Shows the trail of its weapon. */
    void em_atk_eff_call();
    /* Returns whether an obstacle is in the way; angle then points away from it. */
    int atari_Check(f32 *from, f32 *to, f32 &angle);
    /* Updates the fire on a character that is knocked away burning. Its attack passes through both sides, so it sets
       nobody on fire. */
    void em_r1_dm_hinotama_eff_ctrl();
    void deleteWepWork();
    u8 mot_no_ret_wait00();
    u8 mot_no_ret_wait01();
    u8 mot_no_ret_move();
    u8 mot_no_ret_ukagai_l();
    u8 mot_no_ret_ukagai_r();
    u8 mot_no_ret_g_wait();
    u8 mot_no_ret_g_hajiki_r();
    u8 mot_no_ret_g_hajiki_l();
    u8 mot_no_ret_g_hajikare();
    u8 mot_no_ret_atk_wait();
    u8 mot_no_ret_suwari_atk_wait();
    u8 mot_no_ret_atk_end();
    u8 mot_no_ret_dash_atk();
    u8 mot_no_ret_b_atk_1();
    u8 mot_no_ret_b_atk_2();
    u8 mot_no_ret_b_atk_3();
    u8 mot_no_ret_b_atk_4();
    u8 mot_no_ret_s_atk_1();
    u8 mot_no_ret_s_atk_2();
    u8 mot_no_ret_s_atk_3();
    u8 mot_no_ret_s_atk_4();
    /* The horizontal distance. */
    f32 capVu0LengthABnotY(f32 *a, f32 *b);
    void call_GuardSE();
    void call_GuardVoice();
    /* A general who fights the player may order his men to attack. */
    void setKakare();
    virtual void motStopTimerMove();
    virtual void moveBasaraUpTimer();
    cEmBase() : wep00Ptr(NULL), wep01Ptr(NULL), tobiNo(-1) {}
    virtual ~cEmBase() {}
    virtual void Initialize() = 0;
    virtual void r0_init() = 0;
    virtual void R0_die() {}
    virtual void R0_scenario() {}
    virtual int Guard_ck(); /* guard_move() */
    virtual void sub_main();
    /* Handles the events of the motion in this frame: footsteps, sounds, attacks, projectiles. */
    virtual void em_base_seq_move(u32 isEvent);
    virtual void evtReturn() { setRno01(R0_MOVE, R1_WAIT00); }
    /* The same for a specific kind of enemy; group is the group of the effects. */
    virtual void check_Seq_Original(u32, u32) {}
    /* For a specific kind of enemy, called when a hit makes it kneel, fall on its bottom or flinch. */
    virtual void em_original() {}
    virtual void em_kage_set();
    virtual void em_kage_del();
    void setWep00Ptr(cEmWep *wep00Ptr_) { wep00Ptr = wep00Ptr_; }
    void setWep01Ptr(cEmWep *wep01Ptr_) { wep01Ptr = (cEnemy *)wep01Ptr_; }
    cEmWep *getWep00Ptr() { return wep00Ptr; }
    cEnemy *getWep01Ptr() { return wep01Ptr; }
    int *getEmBaseFlgDm() { return &emBaseFlgDm; }
    int *getEmBaseFlgDmOld() { return &emBaseFlgDmOld; }
    u8 get_act_flag() { return act_flag; }
    virtual void em_Tobi_Shot() {}
    virtual void moveY_jumpD();
    virtual void em_oba_hit_ck(); /* collision with other bodies */
    virtual void em_hit_ck();     /* collision with walls */
    /* Decides whether it attacks, guards or charges up. */
    virtual void em_r1_sub_battle_bk();
    void setKyoukouRtn()
    {
        if (ckKyoukou())
            setRno01(R0_MOVE, R1_NIGE);
    }
    virtual void setScrSetTimeMax(s16 scrSetTimeMax_) { scrSetTimeMax = scrSetTimeMax_; }
    s16 getScrSetTime() { return scrSetTime; }
    u8 get_shinobi_type() { return shinobi_type; }
    void set_em2_flag_On(u8 em2_flag_On) { em2_flag |= em2_flag_On; }
    void set_em2_flag_Off(u8 a) { em2_flag &= ~a; }
    u8 get_em2_flag() { return em2_flag; }
    u8 get_DemonType() { return demonType; }
    void set_DemonType(u8 demonType_) { demonType = demonType_; }
    virtual void em_Yarare_set() { createYarareAtWork(0, 0, scale * 15.0f, 0.0f, 0.0f, 0.0f); }
    virtual void em_r1_move_wait00();
    virtual void em_r1_move_wait01();
    virtual void em_r1_move_move();
    virtual void em_r1_move_move2();
    virtual void em_r1_move_ukagai_l();
    virtual void em_r1_move_ukagai_r();
    virtual void em_r1_move_guard();
    virtual void em_r1_move_nige();
    virtual void em_r1_move_side_step_l() { setRno01(R0_MOVE, R1_WAIT01); }
    /* Sets its attack: EM_ATK_TYPE, ATK_ATTR, ATK_SE, number in the combo from 1, the ATK_FLAGs to set and to clear. */
    virtual void em_atk_set(u16 type, u8 attr, u8 se, u16 no, u16 flag, u16 offFlag);
    virtual void R0_damage_base();
    virtual void em_r1_dm_back();
    virtual void em_r1_dm_hikiyose();
    virtual void em_r1_dm_megumi();
    virtual void em_r1_dm_kusi();
    virtual void em_r1_dm_suitori();
    virtual void em_r1_dm_hikiyose2();
    virtual void em_r1_dm_yukidama();
    virtual void em_r1_dm_noke();
    virtual void em_r1_dm_noke_big();
    virtual void em_r1_dm_noke_big_yoroke();
    virtual void em_r1_dm_down();
    virtual void em_r1_dm_down_utu();
    virtual void em_r1_dm_down_utu_oki();
    virtual void em_r1_dm_down_ao();
    virtual void em_r1_dm_down_ao_oki();
    virtual void em_r1_dm_huttobi();
    virtual void em_r1_dm_huttobi_s();
    virtual void em_r1_dm_kaiten_huttobi();
    virtual void em_r1_dm_piyo();
    virtual void em_r1_dm_tatakituke();
    virtual void em_r1_dm_kabe_down();
    virtual void em_r1_dm_hajiki_l();
    virtual void em_r1_dm_hajiki_r();
    virtual void em_r1_dm_hajikare();
    virtual void em_r1_dm_uki_utu_start();
    virtual void em_r1_dm_uki_ao_start();
    virtual void em_r1_dm_uki_ao_loop();
    virtual void em_r1_dm_uki_utu_loop();
    virtual void em_r1_dm_uki_ao_loop_kaiten();
    virtual void em_r1_dm_hiza_tuki_start();
    virtual void em_r1_dm_hiza_tuki_end();
    virtual void em_r1_dm_siri_moti_start();
    virtual void em_r1_dm_siri_moti_end();
    virtual void em_r1_move_b_atk01() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_b_atk02() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_b_atk03() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_b_atk04() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_s_atk01() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_s_atk02() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_s_atk03() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_s_atk04() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_atk_dash() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_jump_up();
    virtual void em_r1_move_jump_top();
    virtual void em_r1_move_jump_down();
    virtual void em_r1_move_jump_ground();
    virtual void em_r1_move_jump_atk_up() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_jump_atk_down() { setRno01(R0_MOVE, R1_WAIT01); }
    virtual void em_r1_move_jump_atk_ground() { setRno01(R0_MOVE, R1_WAIT01); }

    s16 timer;                /* 0x7B0: frame counter within one state */
    s16 timer1;               /* 0x7B2: more counters */
    s16 timer2;               /* 0x7B4 */
    s16 timer3;               /* 0x7B6: another counter: frames until a thrower can attack (cEm18, cEm20) */
    f32 ukagaiSpeed;          /* 0x7B8: speed while circling around its target */
    int voiceNo;              /* 0x7BC: number of its first voice, VOICE_NO_COMMON = the voices of the named enemies */
    int voiceOfs;             /* 0x7C0: always 0; never read */
    u8 shinobi_type;          /* 0x7C4 */
    u8 em2_flag;              /* 0x7C5 */
    u8 field_0x7c6[0x2];      /* 0x7C6: not used */
    u8 act_flag;              /* 0x7C8 */
    u8 demonType;             /* 0x7C9 */
    u8 field_0x7ca[0x2];      /* 0x7CA: padding */
    cEmWep *wep00Ptr;         /* 0x7CC */
    cEnemy *wep01Ptr;         /* 0x7D0 */
    s16 dmSum;                /* 0x7D4: total damage received in quick succession */
    s16 dmSumTime;            /* 0x7D6: frames since the last hit */
    u16 atkType;              /* 0x7D8: EM_ATK_TYPE: its current attack */
    s16 atkUpTime;            /* 0x7DA: frames in which its attacks are stronger */
    int emBaseFlgDm;          /* 0x7DC */
    int emBaseFlgDmOld;       /* 0x7E0 */
    f32 atkPower;             /* 0x7E4 */
    f32 atkPowerAdd;          /* 0x7E8: bonus of the devil mode */
    f32 defence;              /* 0x7EC */
    s16 noGroundTime;         /* 0x7F0: frames without ground below it */
    u8 field_0x7f2[0x2];      /* 0x7F2: padding */
    int tobiNo;               /* 0x7F4: number of the projectile it is about to throw (cTobiCtrl), -1 = none; the players use TOBI_NONE */
    s16 scrSetTime;           /* 0x7F8: frames until its wall collision is checked again */
    s16 scrSetTimeMax;        /* 0x7FA */
    f32 turnStep;             /* 0x7FC: rotation per frame */
    ATK_CK_WORK atk;          /* 0x800: its attack */
    int field_0x838;          /* 0x838: only set to 0 */
    f32 nigeAng;              /* 0x83C: direction in which it runs away */
    f32 walkSpeed;            /* 0x840: speed of the walking motion */
    u8 nextAlpha;             /* 0x844: alpha for drawing */
    u8 wallKind;              /* 0x845: 0 = tests the walls for enemies, otherwise those for the player */
    u8 dmKind;                /* 0x846: ATK_CK_WORK::ATK_KIND of the received hit, adjusted to this enemy */
    u8 jumpDown;              /* 0x847: 1 = has passed the top of its jump */
    u8 field_0x848[0x8];      /* 0x848: padding */
    VEC jumpMove;             /* 0x850: movement per frame during a jump */
    int shieldLife;           /* 0x860: remaining strength of the shield of a cEm16, -1 = no shield */
    u8 field_0x864[0xC];      /* 0x864: padding */
    /* size 0x870 or more */
};

/* The joints of a soldier */
enum
{
    PARTS_ROOT = 0,
    PARTS_BODY = 1,
    PARTS_HEAD = 2,
    PARTS_ARM_R = 3,
    PARTS_HAND_R = 5,
    PARTS_ARM_L = 6,
    PARTS_HAND_L = 8,
    PARTS_LEG_R = 10,
    PARTS_FOOT_R = 12,
    PARTS_LEG_L = 13,
    PARTS_FOOT_L = 15
};

enum
{
    /* The flags of most motions */
    MOT_FLG_DEFAULT = _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP
};

/* The motions shared by all enemies. */
enum
{
    MOT_DM_NOKE = 0x75,
    MOT_DM_NOKE_2 = 0x76,
    MOT_DM_BACK = 0x77,
    MOT_DM_NOKE_BIG = 0x79,
    MOT_DM_NOKE_BIG_2 = 0x7A,
    MOT_DM_DOWN = 0x7B,
    MOT_DM_HUTTOBI_START = 0x7C,
    MOT_DM_HUTTOBI_LOOP = 0x7D,
    MOT_DM_HUTTOBI_END = 0x7E,
    MOT_DM_BOUND_AO = 0x7F, /* bounces once more on its back */
    MOT_DM_LIE_AO = 0x81,
    MOT_DM_LIE_UTU = 0x82,
    MOT_DM_KAITEN_START = 0x83,
    MOT_DM_KAITEN_LOOP = 0x84,
    MOT_DM_KAITEN_END = 0x85,
    MOT_DM_UKI_AO_START = 0x86,
    MOT_DM_UKI_AO_LOOP = 0x87,
    MOT_DM_UKI_AO_END = 0x88,
    MOT_DM_UKI_UTU_START = 0x89,
    MOT_DM_UKI_UTU_LOOP = 0x8A,
    MOT_DM_UKI_UTU_END = 0x8B,
    MOT_DM_UKI_AO_KAITEN = 0x8C,
    MOT_DM_FLY = 0x8E, /* turns over several times in the air and lands on its back */
    MOT_DM_UTU_OKI = 0x90,
    MOT_DM_AO_OKI = 0x91,
    MOT_DM_PIYO = 0x92,
    MOT_DM_PIYO_END = 0x93,
    MOT_DM_DOWN_2 = 0x95,
    MOT_DM_YOROKE_START = 0xA3,
    MOT_DM_YOROKE_LOOP = 0xA4,
    MOT_DM_YOROKE_END = 0xA5,
    MOT_SHINOBI_WAIT = 0xBF,
    MOT_JUMP_UP = 0xC0,
    MOT_JUMP_TOP = 0xC1,
    MOT_JUMP_DOWN = 0xC2,
    MOT_JUMP_GROUND = 0xC3,
    MOT_DM_HIZA_TUKI_START = 0xC9,
    MOT_DM_HIZA_TUKI_LOOP = 0xCA,
    MOT_DM_HIZA_TUKI_STOP = 0xCB,
    MOT_DM_HIZA_TUKI_WAIT = 0xCC,
    MOT_DM_HIZA_TUKI_END = 0xCD,
    MOT_DM_SIRI_MOTI_START = 0xCE,
    MOT_DM_SIRI_MOTI_LOOP = 0xCF,
    MOT_DM_SIRI_MOTI_STOP = 0xD0,
    MOT_DM_SIRI_MOTI_WAIT = 0xD1,
    MOT_DM_SIRI_MOTI_END = 0xD2
};

/* The matrix of a joint, as the effects need it. */
inline f32 (*partsMat(cParts *parts))[4][4]
{
    return (f32 (*)[4][4])parts->getWMatUniq();
}

/* The scale of each EM_TYPE. */
extern f32 em_scale_tbl[27];
/* The ATK_CK_WORK::ATK_KIND of each attack in a combo, by EM_ATK_TYPE. */
extern u8 em_atk_kind_tbl[][cEmBase::EM_ATK_NO_MAX];

#endif
