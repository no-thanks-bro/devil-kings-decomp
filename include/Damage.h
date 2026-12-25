#ifndef DAMAGE_H
#define DAMAGE_H

#include "libc.h"
#include "types.h"
#include "vec.h"

class cEnemy;

/* How the target flies and turns; values without a flag here follow from the kind of the attack. */
struct ATK_PARAM
{
    enum ATK_PARAM_FLAG
    {
        ATK_PARAM_FLY = 0x01,
        ATK_PARAM_ZMOVE = 0x02,
        ATK_PARAM_ANG_Y = 0x04,
        ATK_PARAM_BLOCK_TIME = 0x08,
        ATK_PARAM_DM_CNT = 0x10
    };

    u32 flag;         /* 0x00: ATK_PARAM_FLAG */
    f32 flySpeedY;    /* 0x04 */
    f32 flyAddY;      /* 0x08 */
    f32 flySpeedY2;   /* 0x0C: the same for a target that is already in the air */
    f32 flyAddY2;     /* 0x10 */
    f32 zMove;        /* 0x14: speed at which the target is pushed back */
    f32 angY;         /* 0x18: direction of the push */
    u16 blockTime;    /* 0x1C: how long the motion of the target freezes */
    s16 dmCnt;        /* 0x1E: how long the target cannot be hit again */
};

/* The properties of an attack. */
class ATK_CK_WORK
{
public:
    enum ATK_FLAG
    {
        ATK_FLAG_PASS_ENEMY = 0x01,   /* goes through enemies */
        ATK_FLAG_PASS_PL = 0x02,      /* goes through the player */
        ATK_FLAG_PASS_FRIEND = 0x04,  /* goes through the player and his allies */
        ATK_FLAG_08 = 0x08,           /* set for special attacks, projectiles and bombs; never read */
        ATK_FLAG_NO_FRIEND = 0x10,    /* does not harm allies */
        ATK_FLAG_CRITICAL = 0x20,     /* can be a critical hit */
        ATK_FLAG_PIYO = 0x40,         /* stuns */
        ATK_FLAG_NO_GUARD = 0x80,     /* cannot be guarded */
        ATK_FLAG_HINOTAMA = 0x100,    /* the target flies away burning */
        ATK_FLAG_NO_MARK = 0x200,     /* no hit spark */
        ATK_FLAG_NO_DEFENCE = 0x400,  /* ignores the defence */
        ATK_FLAG_NO_PIYO = 0x800,     /* never stuns */
        ATK_FLAG_NO_ENEMY = 0x1000,   /* does not harm enemies */
        ATK_FLAG_WEAK = 0x2000,       /* a light hit of a series: nobody flinches, and with the dark attribute the attacker regains less health */
        ATK_FLAG_NO_DIE = 0x4000,     /* a player without health does not die; nothing sets it */
        ATK_FLAG_NO_COMBO = 0x8000,   /* does not count for a combo */
        ATK_FLAG_SET_YARARE_EM = 0x10000, /* only for SET_YARARE: an attack by an enemy */
        ATK_FLAG_SHIELD_BREAK = 0x20000, /* breaks a shield at once */
        ATK_FLAG_KILL = 0x40000       /* kills at once */
    };
    /* What happens to a soldier who stands (cEmBase::Dm_ck). A playable character (cPl::Dm_ck) on the ground only flinches from
       1, 11, 12, 14, 15, 17 to 20, 22 and 23. */
    enum ATK_KIND
    {
        ATK_KIND_WEAK = 0,            /* the target staggers; a player can withstand the first hit */
        ATK_KIND_NOKE = 1,            /* the target staggers */
        ATK_KIND_HUTTOBI = 2,         /* the target is knocked away */
        ATK_KIND_DOWN = 3,            /* the target falls down on the spot */
        ATK_KIND_FLY_HIGH = 4,
        ATK_KIND_FLY = 5,
        ATK_KIND_FLY_FAR = 6,
        ATK_KIND_HUTTOBI_2 = 7,       /* the same as 2, but a player who bounces on the ground is thrown up */
        ATK_KIND_HAJIKI = 8,          /* an attack deflected by the guard: the attacker falls on his bottom */
        ATK_KIND_RENDA = 9,           /* one of many quick hits: the next one can hit after 5 frames */
        ATK_KIND_HIKIYOSE = 10,       /* pulls the target in */
        ATK_KIND_HIZA_TUKI = 11,      /* the target falls to its knees */
        ATK_KIND_SIRI_MOTI = 12,      /* the target falls on its bottom */
        ATK_KIND_SIBIRE = 13,         /* poison: paralyses a player; no effect on a stunned one */
        ATK_KIND_MEGUMI = 14,         /* kills a common soldier at once */
        ATK_KIND_PUSH_FAR = 15,       /* the target staggers far back, turned slightly */
        ATK_KIND_YUKIDAMA = 16,       /* a snowball */
        ATK_KIND_KUSI = 17,           /* the target is impaled */
        ATK_KIND_SUITORI = 18,        /* drains the target's health: no spark */
        ATK_KIND_PUSH = 19,           /* pushes the target along in front of the attacker */
        ATK_KIND_HIKIYOSE2 = 20,
        ATK_KIND_FLY_HIGH_2 = 21,
        ATK_KIND_SIRI_MOTI_STOP = 22, /* the same as 1; only special attack 2 of cPl10. em_r1_dm_siri_moti_start() has a fall with a short
                                         freeze for it, which is never reached */
        ATK_KIND_HIZA_TUKI_FAR = 23   /* the same as 11, knocked back farther; nothing sets it */
    };
    enum ATK_TYPE
    {
        ATK_TYPE_L2 = 17,
        ATK_TYPE_THUNDER = 20, /* the lightning around a character that was hit by thunder */
        ATK_TYPE_TAMA = 24, /* a projectile thrown by an enemy */
        ATK_TYPE_HINOTAMA = 25, /* an enemy that flies away burning */
        ATK_TYPE_EM_B = 19 /* cEmBase::EM_ATK_TYPE_B; also bombs and the machinery of the rooms */
    };
    enum ATK_ATTR
    {
        ATK_ATTR_FIRE = 0,
        ATK_ATTR_THUNDER = 1,
        ATK_ATTR_ICE = 2,
        ATK_ATTR_DARK = 3,
        ATK_ATTR_4 = 4,
        ATK_ATTR_NONE = 5
    };
    enum ATK_SE
    {
        /* The attacks of a player (cPl::calcAttackAttrSub) */
        ATK_SE_PL_L = 0,
        ATK_SE_PL_JUMP_H = 1,
        ATK_SE_PL_JUMP_L = 2,
        ATK_SE_PL_L2 = 3,
        ATK_SE_PL_SP = 4,
        ATK_SE_PL_RYUHA0 = 5,
        ATK_SE_PL_RYUHA1 = 6,
        ATK_SE_PL_RYUHA2 = 7,
        ATK_SE_PL_RYUHA3 = 8,
        ATK_SE_PL_RYUHA4 = 9,
        ATK_SE_PL_RYUHA5 = 10,
        ATK_SE_PL_RYUHA6 = 11,
        ATK_SE_PL_RYUHA7 = 12,
        ATK_SE_PL_RYUHA8 = 13,
        ATK_SE_PL_RYUHA9 = 14,
        ATK_SE_PL_GUARD_HAJIKI = 15,
        ATK_SE_THUNDER = 0x10,
        /* The weapons of the soldiers (cEmBase::em_check_WepType_SE) */
        ATK_SE_SWORD = 0x10,
        ATK_SE_SPEAR = 0x11,
        ATK_SE_WEP002 = 0x12,
        ATK_SE_WEP005 = 0x13,
        ATK_SE_WEP010 = 0x14,
        ATK_SE_WEP009 = 0x15,
        ATK_SE_WEP015 = 0x16,
        ATK_SE_WEP003 = 0x17,
        ATK_SE_ASHI = 0x18, /* the foot and the scythe of cEm24 */
        ATK_SE_UMA = 0x19, /* a horse: the charge of cEm26, the attacks of cEm35; also the special attack of cEm08 */
        ATK_SE_KAMA = 0x1A,
        ATK_SE_SMALL_GEAR = 0x1B,
        ATK_SE_GEAR = 0x1C,
        ATK_SE_NONE = 0x1D
    };
    /* The weight of the weapon. GUESS: the names */
    enum POWER_TYPE
    {
        POWER_LIGHT = 0,
        POWER_NORMAL = 1,
        POWER_HEAVY = 2 /* breaks a guard sooner, knocks back farther */
    };
    /* Resets all but the members no, type, attr and se. */
    void init()
    {
        powerType = POWER_NORMAL;
        hitSe = 0;
        memset(&param, 0, sizeof(param));
        flag = 0;
        range = 1.0f;
        power = 0.0f;
        kind = 0;
        hitSe = 0;
        basaraUpTime = 0;
    }
    ATK_CK_WORK() { init(); }

    f32 range;       /* 0x00: radius of the attack */
    f32 power;       /* 0x04: the damage */
    u8 no;           /* 0x08: number of the hit in a combo */
    u8 type;         /* 0x09: cPl::CPL_ATK_TYPE */
    s16 basaraUpTime; /* 0x0A: for cEnemy::basaraUpTime of the target, 0 = no change */
    u32 flag;        /* 0x0C: ATK_FLAG */
    u8 kind;         /* 0x10: ATK_KIND */
    u8 powerType;    /* 0x11: POWER_TYPE */
    u8 hitSe;        /* 0x12: the kind of hit sound for cPl::getlAttackHitCode(): 0 swords, 1 spears, scythes and the bow, 2 cPl05 and cPl11,
                        3 the discs of cPl09 and cPl15, 4 and 10 the guns of cPl04, 5 the gun of cPl03, 9 the rest; nothing sets 6 to 8 */
    ATK_PARAM param; /* 0x14 */
    u8 attr;         /* 0x34: ATK_ATTR */
    u8 se;           /* 0x35: number of the sound */
};

/* The sounds of these attacks, in cEmCtrl::dmSeBankNo */
enum
{
    SE_HIT_UMA = 0x32,
    SE_HIT_SWORD = 0xC9, /* and 0xCA */
    SE_HIT_SPEAR = 0xCC, /* and 0xCD */
    SE_HIT_WEP002 = 0xCF, /* only for hits on the player and on horses */
    SE_HIT_WEP005 = 0xD1,
    SE_HIT_WEP010 = 0xD2,
    SE_HIT_WEP003 = 0xD5,
    SE_HIT_WEP015 = 0xD8,
    SE_HIT_WEP009 = 0xDA
};

/* The hit sounds in the sound bank of the stage */
enum
{
    STAGE_SE_HIT_SMALL_GEAR = 4,
    STAGE_SE_HIT_GEAR_TAKAMATSU = 6, /* in STAGE_TAKAMATSU */
    STAGE_SE_HIT_GEAR = 7,
    STAGE_SE_HIT_ASHI = 0x34,
    STAGE_SE_HIT_KAMA = 0x35
};

/* The hit that an enemy or a player has received. */
struct DAMAGE_WORK
{
    VEC pos;         /* 0x00: position of the attacker; if there is none, the start of the attack */
    ATK_CK_WORK atk; /* 0x10 */
    f32 ang;         /* 0x48: direction of the hit: where the attacker faces */
    f32 effAng;      /* 0x4C: direction of the hit spark, relative to the target */
    u32 emflg;       /* 0x50: cEnemy::emflg of the attacker */
    u32 uniqueId;    /* 0x54: cEnemy::uniqueId of the attacker */
    u16 field_0x58;  /* 0x58: only set to 0 */
    u16 isHit;       /* 0x5A */
    u16 partsNo;     /* 0x5C: the joint that was hit */
};

class cYarare;

/* Checks which targets an attack hits. */
class cDamage
{
public:
    enum
    {
        ATK_HIT_MAX = 8 /* number of targets that are remembered for the attacker */
    };

    virtual ~cDamage() {}
    /* An attack by em from start to end (NULL: at a single point); parent is not hit either: what em is attached to, or who fired it. */
    void init_atk(cEnemy *em, f32 *start, f32 *end, ATK_CK_WORK *atk, cEnemy *parent);
    /* The attack has hit target at yarare: fills target->dm. */
    void hit_param_set(cEnemy *target, cYarare *yarare);
    /* Tests all targets; returns whether a character or a projectile was hit. */
    int attack_ck();

    VEC start;        /* 0x00 */
    VEC end;          /* 0x10 */
    f32 *pStart;      /* 0x20 */
    f32 *pEnd;        /* 0x24: NULL = no end point */
    cEnemy *em;       /* 0x28: the attacker, NULL = none */
    cEnemy *parent;   /* 0x2C */
    ATK_CK_WORK *atk; /* 0x30 */
    u32 emflg;        /* 0x34: cEnemy::emflg for an attack without an attacker; nothing sets it */
    /* 0x38: virtual table */
    /* size 0x40 */
};

extern cDamage DmCtrl; /* 0x619390 */

/* An attack by em along the line from start to end; returns whether it hit. */
int Attack_ck(cEnemy &em, f32 *start, f32 *end, ATK_CK_WORK &work);
/* An attack by a projectile that em has fired; em itself is not hit. */
int Attack_ck_tama(cEnemy &tama, cEnemy *em, f32 *start, f32 *end, ATK_CK_WORK &work);
/* An attack at pos without an attacker: a wheel, a cannon. */
int Attack_ck_no_enemy(f32 *pos, ATK_CK_WORK &work);
/* Returns whether two spheres touch. */
int Ball_at_ck(VEC &a, f32 radiusA, VEC &b, f32 radiusB);

#endif
