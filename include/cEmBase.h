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
    enum /* rno0 */
    {
        R0_INIT = 0,
        R0_MOVE = 1,
        R0_DAMAGE = 3
    };
    enum /* rno1 of r0_move() */
    {
        R1_WAIT00,       /* it stands; a general gathers his strength here (EMBASEFLG_ATK_UP) */
        R1_WAIT01,       /* it stands */
        R1_MOVE,         /* it walks to movePos */
        R1_MOVE2,        /* it walks straight on as long as the motion lasts */
        R1_UKAGAI_L,     /* it walks around its target and waits for its chance */
        R1_UKAGAI_R,
        R1_B_ATK01,      /* the strong blows */
        R1_B_ATK02,
        R1_B_ATK03,
        R1_B_ATK04,
        R1_S_ATK01,      /* the weak ones */
        R1_S_ATK02,
        R1_S_ATK03,
        R1_S_ATK04,
        R1_ATK_DASH,     /* it runs at its target and strikes */
        R1_JUMP_UP,
        R1_JUMP_TOP,
        R1_JUMP_DOWN,
        R1_JUMP_GROUND,
        R1_JUMP_ATK_UP,
        R1_JUMP_ATK_DOWN,
        R1_JUMP_ATK_GROUND,
        R1_GUARD = 23,
        R1_NIGE = 25     /* it runs away in panic */
    };
    enum /* rno1 of R0_damage_base() */
    {
        R1_DM_BACK,             /* it staggers from a blow in its back */
        R1_DM_HIKIYOSE,         /* it is pulled to the one who struck */
        R1_DM_NOKE,             /* it staggers */
        R1_DM_NOKE_BIG,         /* it staggers from a heavy blow */
        R1_DM_NOKE_BIG_YOROKE,  /* the same, but it reels on for a while */
        R1_DM_DOWN,             /* it sinks down where it stands */
        R1_DM_DOWN_UTU,         /* it lies face down */
        R1_DM_DOWN_AO,          /* it lies face up */
        R1_DM_HUTTOBI,          /* it flies away */
        R1_DM_KAITEN_HUTTOBI,   /* the same, spinning */
        R1_DM_HUTTOBI_S,        /* only the end of the flight; nothing sets it */
        R1_DM_DOWN_UTU_OKI = 12, /* it gets up */
        R1_DM_DOWN_AO_OKI,
        R1_DM_PIYO,             /* it is dizzy */
        R1_DM_TATAKITUKE,       /* it hits the ground on its back; nothing sets it */
        R1_DM_KABE_DOWN,        /* it has flown against a wall and sinks down */
        R1_DM_HAJIKI_L,         /* its guard holds; nothing sets this one, */
        R1_DM_HAJIKI_R,         /* always this one; it may strike back */
        R1_DM_HAJIKARE,         /* its guard is broken */
        R1_DM_UKI_UTU_START,    /* it is thrown up, face down */
        R1_DM_UKI_AO_START,     /* and face up */
        R1_DM_UKI_AO_LOOP,      /* it is hit again in the air */
        R1_DM_UKI_UTU_LOOP,
        R1_DM_UKI_AO_LOOP_KAITEN, /* it is thrown up from the ground, spinning */
        R1_DM_HIZA_TUKI_START,  /* it falls on its knees */
        R1_DM_HIZA_TUKI_END,    /* it kneels and stands up */
        R1_DM_SIRI_MOTI_START,  /* it falls on its seat */
        R1_DM_SIRI_MOTI_END,    /* it sits and stands up */
        R1_DM_MEGUMI,           /* it turns round and round and fades away */
        R1_DM_KUSI,             /* it is run through and hangs there for a while */
        R1_DM_YUKIDAMA,         /* it sticks to a snowball (onMatObj) */
        R1_DM_SUITORI,          /* it is held by one that sucks its life out */
        R1_DM_HIKIYOSE2         /* it stumbles towards the one who struck */
    };
    enum EM_ATK_TYPE
    {
        EM_ATK_TYPE_B = 19, /* the strong blows */
        EM_ATK_TYPE_S = 20, /* the weak ones */
        EM_ATK_TYPE_DASH = 21,
        EM_ATK_TYPE_HAMMER = 22,   /* what is so heavy that the ground shakes */
        EM_ATK_TYPE_TOSSHIN = 23,  /* it throws itself at its target */
        EM_ATK_NO_MAX = 4 /* the blows of a row */
    };
    enum /* emBaseFlgDm: what R0_damage_base() does with it, for one frame */
    {
        DMFLG_KNEEL = 0x2000,        /* it goes down on its knees */
        DMFLG_KUSI = 0x4000,         /* it is run through */
        DMFLG_LIE_UTU = 0x8000,      /* it has come to rest face down */
        DMFLG_LIE_AO = 0x10000,      /* it has come to rest face up */
        DMFLG_SIT = 0x1000,          /* it falls on its seat */
        DMFLG_SIT_WAIT = 0x20000,    /* it sits, just before it stands up */
        DMFLG_KNEEL_WAIT = 0x40000,  /* it kneels, just before it stands up */
        DMFLG_AIR_UTU = 0x80000,     /* in the air face down */
        DMFLG_LIE = 0x100000,        /* it lies still after its fall, only few blows work */
        DMFLG_OKI = 0x200000,        /* it gets up from the ground */
        DMFLG_PIYO = 0x400000,       /* it is dizzy */
        DMFLG_800000 = 0x800000,     /* nothing sets it */
        DMFLG_HUTTOBI = 0x1000000,   /* it flies away */
        DMFLG_AIR_AO = 0x2000000,    /* in the air face up */
        DMFLG_AIR = DMFLG_AIR_UTU | DMFLG_AIR_AO, /* it is in the air */
        DMFLG_DOWN_UTU = 0x10000000, /* it has just hit the ground, face down */
        DMFLG_DOWN_AO = 0x20000000,  /* and face up */
        DMFLG_DOWN = DMFLG_DOWN_UTU | DMFLG_DOWN_AO,
        DMFLG_COLLAPSE = 0x40000000, /* it sinks down where it stands */
        DMFLG_LOW = 0x80000000,      /* it reels, kneels or sits, but does not fall */
        DMFLG_NO_STAND = DMFLG_AIR | DMFLG_LIE | DMFLG_DOWN, /* one of these: it does not stand on its feet */
        /* one of these: basaraUpTime waits */
        DMFLG_BASARA_UP_STOP = DMFLG_NO_STAND | DMFLG_SIT_WAIT | DMFLG_KNEEL_WAIT | DMFLG_PIYO,
        /* one of these: basaraUpKeizokuTime goes on */
        DMFLG_BASARA_UP_KEIZOKU = DMFLG_AIR | DMFLG_DOWN | DMFLG_HUTTOBI | DMFLG_PIYO
    };
    enum /* shinobi_type */
    {
        SHINOBI_TYPE_NORMAL = 0,
        SHINOBI_TYPE_FLY = 1,    /* it flies */
        SHINOBI_TYPE_NO_HIDE = 2 /* it does not vanish in smoke either */
    };
    enum /* demonType */
    {
        DEMON_TYPE_WING = 1, /* a ninja with wings */
        DEMON_TYPE_AKE = 2,  /* a general of Akechi with EM_TYPE_BUSYOU_14 or 15; nothing asks for it */
        DEMON_TYPE_KAMA = 3 /* it can throw itself spinning at its target */
    };
    enum /* voiceNo */
    {
        VOICE_NO_ZAKO_1 = 60, /* the soldiers have one of three */
        VOICE_NO_ZAKO_2 = 80,
        VOICE_NO_ZAKO_3 = 100,
        VOICE_NO_SHINOBI = 120,
        VOICE_NO_FRIEND = 140,  /* all friends */
        VOICE_NO_LARGE_1 = 160, /* EM_TYPE_IWA and EM_TYPE_HAMMER */
        VOICE_NO_LARGE_2 = 180, /* EM_TYPE_TOSSHIN and EM_TYPE_FIRE */
        VOICE_NO_COMMON = 0xDC /* one with a name: VOICE_NAME_... */
    };
    enum /* the same for all, in the same bank */
    {
        VOICE_NIGE = 0x32,  /* it runs away in panic; 5 of them */
        VOICE_WAIT = 0x37,  /* a soldier talks while he waits; 3 */
        VOICE_KAKARE = 0xC5 /* a general sends his men forward; 4 */
    };
    enum /* the voices of a soldier, counted from voiceNo */
    {
        VOICE_DM_WEAK = 0, /* a light blow; 3 of them */
        VOICE_DM = 3,      /* any other blow; 2 */
        VOICE_DM_HUTTOBI = 5,
        VOICE_DIE = 6,
        VOICE_DIE_BIG = 9, /* another one of EM_TYPE_IWA and EM_TYPE_HAMMER */
        VOICE_S_ATK = 7,   /* 3 of them */
        VOICE_B_ATK = 10,  /* 2 */
        VOICE_GUARD = 12,
        VOICE_HAJIKARE = 13,
        VOICE_DASH_ATK = 14,
        VOICE_JUMP_ATK = 15
    };
    enum /* the same for one with a name */
    {
        VOICE_NAME_DM_WEAK = VOICE_NO_COMMON, /* 6 of them */
        VOICE_NAME_DM = 0xE2,         /* 4 */
        VOICE_NAME_DM_HUTTOBI = 0xE6, /* 2 */
        VOICE_NAME_DIE = 0xE8,        /* 5 */
        VOICE_NAME_S_ATK = 0xED, /* 5 of them */
        VOICE_NAME_B_ATK = 0xF2, /* 4 */
        VOICE_NAME_GUARD = 0xF6,
        VOICE_NAME_HAJIKARE = 0xF7,
        VOICE_NAME_DASH_ATK = 0xF8,
        VOICE_NAME_JUMP_ATK = 0xF9
    };
    enum /* em2_flag */
    {
        EM2_FLAG_NORIDE = 0x1, /* it slides down a slope */
        EM2_FLAG_HIDE = 0x2    /* it has vanished in a cloud of smoke (cEm06) */
    };

    virtual void Main();
    virtual void Release();
    void em_base_initialize();
    void em_base_init();
    void em_base_wep_init();
    /* The ATK_CK_WORK::ATK_SE of its weapon. */
    u8 em_check_WepType_SE();
    virtual void r0_move();
    /* Whether it is a general; all makes no difference. */
    int busyouCk(u32 all);
    void piyo_stop();
    /* What a blow does while it guards; returns whether the guard has taken it. */
    int guard_move();
    /* Works on the blow that it took: life, sound, effects, combo and its next state. */
    virtual void Dm_ck();
    /* More damage through what the player wears. */
    void Pl_Item_Kouka(int &damage);
    /* Sets jumpMove for a jump to that place; 0 = it is too far away or too high. */
    int set_moveXZ_jumping(f32 *from, f32 *to);
    void set_moveXZ_jumping_Direct(f32 *out, f32 *move);
    void moveXZ_jumping();
    void moveY_jumpU();
    /* Whether it is past the top; it does not go through a ceiling. */
    int moveY_jumpU_sub();
    /* Whether it has reached the ground. */
    int moveY_jumpD_sub();
    /* It slides down poly, a slope too steep to stand on. */
    void em_moveY_noride_proc(u32 *poly);
    /* The height of one that does not jump. */
    void em_pos_setY();
    /* getPosY() that also gives the direction in which the ground faces. */
    f32 getPosY_2(u32 kind, f32 *normal);
    virtual void kageDispSet(u8);
    /* The sound of the blow that it took. */
    void hit_se_call();
    /* The trail of its weapon. */
    void em_atk_eff_call();
    /* Whether something stands in the way; angle is then a direction away from it. */
    int atari_Check(f32 *from, f32 *to, f32 &angle);
    /* The fire on one that flies away; it burns others. */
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
    /* The distance along the ground. */
    f32 capVu0LengthABnotY(f32 *a, f32 *b);
    void call_GuardSE();
    void call_GuardVoice();
    /* A general who fights with the player may send his men forward. */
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
    /* What the motion starts in this frame: steps, sounds, blows, shots. */
    virtual void em_base_seq_move(u32 isEvent);
    virtual void evtReturn() { setRno01(R0_MOVE, R1_WAIT00); }
    /* The same for one kind of enemy; group is that of the effects. */
    virtual void check_Seq_Original(u32, u32) {}
    /* For one kind of enemy, at the start of a blow and when it staggers. */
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
    virtual void em_oba_hit_ck(); /* other bodies */
    virtual void em_hit_ck();     /* walls */
    /* Whether it strikes, guards or gathers its strength now. */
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
    /* Its blow: EM_ATK_TYPE, ATK_ATTR, ATK_SE, which one of a row from 1 on, ATK_FLAG to add and to take away. */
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

    s16 timer;                /* 0x7B0: counts within one step */
    s16 timer1;               /* 0x7B2: more of them */
    s16 timer2;               /* 0x7B4 */
    s16 timer3;               /* 0x7B6: frames until it may strike */
    f32 ukagaiSpeed;          /* 0x7B8: how fast it walks around its target */
    int voiceNo;              /* 0x7BC: the first one of its voices, VOICE_NO_COMMON = those that all share */
    int voiceOfs;             /* 0x7C0: always 0; never read */
    u8 shinobi_type;          /* 0x7C4 */
    u8 em2_flag;              /* 0x7C5 */
    u8 field_0x7c6[0x2];      /* 0x7C6: not used */
    u8 act_flag;              /* 0x7C8 */
    u8 demonType;             /* 0x7C9 */
    u8 field_0x7ca[0x2];      /* 0x7CA: padding */
    cEmWep *wep00Ptr;         /* 0x7CC */
    cEnemy *wep01Ptr;         /* 0x7D0 */
    s16 dmSum;                /* 0x7D4: the damage of the blows that it took one soon after the other */
    s16 dmSumTime;            /* 0x7D6: frames since the last one */
    u16 atkType;              /* 0x7D8: EM_ATK_TYPE: with what it strikes now */
    s16 atkUpTime;            /* 0x7DA: frames in which its blows are harder */
    int emBaseFlgDm;          /* 0x7DC */
    int emBaseFlgDmOld;       /* 0x7E0 */
    f32 atkPower;             /* 0x7E4 */
    f32 atkPowerAdd;          /* 0x7E8: what devil mode adds */
    f32 defence;              /* 0x7EC */
    s16 noGroundTime;         /* 0x7F0: frames without ground under it */
    u8 field_0x7f2[0x2];      /* 0x7F2: padding */
    int tobiNo;               /* 0x7F4: what it is about to throw (cTobiCtrl), -1 = nothing; the players have TOBI_NONE for it */
    s16 scrSetTime;           /* 0x7F8: frames until it looks at the walls again */
    s16 scrSetTimeMax;        /* 0x7FA */
    f32 turnStep;             /* 0x7FC: how far it turns in a frame */
    ATK_CK_WORK atk;          /* 0x800: its blow */
    int field_0x838;          /* 0x838: only set to 0 */
    f32 nigeAng;              /* 0x83C: where one that runs away turns to */
    f32 walkSpeed;            /* 0x840: how fast the motion for walking runs */
    u8 nextAlpha;             /* 0x844: how transparent it is drawn */
    u8 wallKind;              /* 0x845: 0 = the walls for enemies, else those for the player */
    u8 dmKind;                /* 0x846: ATK_CK_WORK::ATK_KIND of the blow it took, as it works on this one */
    u8 jumpDown;              /* 0x847: it is past the top of its jump */
    u8 field_0x848[0x8];      /* 0x848: padding */
    VEC jumpMove;             /* 0x850: how far it jumps in a frame */
    int shieldLife;           /* 0x860: what the shield of a cEm16 still holds, -1 = it has none */
    u8 field_0x864[0xC];      /* 0x864: padding */
    /* size 0x870 or more */
};

/* The parts of a soldier */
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

/* The motions that all have. */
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
    MOT_DM_BOUND_AO = 0x7F, /* GUESS: it bounces once more on its back */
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
    MOT_DM_FLY = 0x8E, /* GUESS: stiff through the air */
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
    MOT_DM_HIZA_TUKI_SLIDE = 0xCA,
    MOT_DM_HIZA_TUKI_STOP = 0xCB,
    MOT_DM_HIZA_TUKI_WAIT = 0xCC,
    MOT_DM_HIZA_TUKI_END = 0xCD,
    MOT_DM_SIRI_MOTI_START = 0xCE,
    MOT_DM_SIRI_MOTI_SLIDE = 0xCF,
    MOT_DM_SIRI_MOTI_STOP = 0xD0,
    MOT_DM_SIRI_MOTI_WAIT = 0xD1,
    MOT_DM_SIRI_MOTI_END = 0xD2
};

/* The place of a part as the effects want it. */
inline f32 (*partsMat(cParts *parts))[4][4]
{
    return (f32 (*)[4][4])parts->getWMatUniq();
}

/* How large each EM_TYPE is. */
extern f32 em_scale_tbl[27];
/* The ATK_CK_WORK::ATK_KIND of each blow of a row, by EM_ATK_TYPE. */
extern u8 em_atk_kind_tbl[][cEmBase::EM_ATK_NO_MAX];

#endif
