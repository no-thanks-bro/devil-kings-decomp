#ifndef CPL_H
#define CPL_H

#include "cEnemyHuman.h"
#include "cEffSys.h"
#include "cEmGroupInfo.h"
#include "main.h"
#include "vec.h"

class ATK_CK_WORK;
struct EMPL_ACTION;
class cPlWep;
struct _PLAYER_PARAM;
class cEnemy;
class cObj;

#define PL_AIR_SPEED (120.0f * 0.01f) /* cPl::airSpeed of every player. GUESS: in percent */

#define FLOOR_DEPTH 10000.0f /* the maximum distance at which the ground below is searched */

/* Special character numbers; the others are LORD_... (cGame.h). */
enum PL_ID
{
    PL_ID_MAX = 16,
    PL_ID_MECHA = 21 /* cPl11 as a machine: it has its own sounds */
};

/* cPl::plStatus: the state of the player in this frame */
enum PL_STATUS
{
    PL_STATUS_RUN = 0x1,
    PL_STATUS_NO_TURN = 0x2,      /* does not turn towards the stick or the target */
    PL_STATUS_TURN_SLOW = 0x4,    /* turns only slowly towards the stick */
    PL_STATUS_ATTACK = 0x8,       /* attacks; nearby enemies raise their guard */
    PL_STATUS_GUARD_LOOP = 0x10,  /* holds the guard up */
    PL_STATUS_GUARD = 0x20,       /* has just guarded a hit */
    PL_STATUS_DM = 0x40,          /* is being hit */
    PL_STATUS_JUMP_U = 0x80,      /* in the air, rising */
    PL_STATUS_JUMP_D = 0x100,     /* in the air, falling */
    PL_STATUS_COMBO_TIMER_STOP = 0x400, /* the combo timer is stopped; nothing sets it */
    PL_STATUS_ATTACK_END = 0x1000, /* the attack is over or can be cancelled; never tested */
    PL_STATUS_ATK_R = 0x2000,     /* the sequence activates the right weapon, plWep[0] */
    PL_STATUS_NO_MOVE = 0x4000,   /* keeps its position, whatever its motion does */
    PL_STATUS_RYUHA = 0x8000,
    PL_STATUS_SP_COMBO = 0x10000, /* in the super combo */
    PL_STATUS_NO_FLINCH = 0x20000, /* a hit does not interrupt it, but does 50% more damage */
    PL_STATUS_NO_MOVE_Y = 0x40000, /* its height is not changed by jumps, falls or the ground; nothing sets it */
    PL_STATUS_KAIHI = 0x80000,    /* dodges */
    PL_STATUS_ATK_L = 0x100000,   /* the sequence activates the left weapon, plWep[1] */
    PL_STATUS_DOWN_KAIHI_OK = 0x200000, /* a hit pulls it in or launches it: the jump button lets it escape */
    PL_STATUS_ATK_HIT = 0x400000, /* its attack has hit */
    PL_STATUS_ATK_HAJIKARE = 0x3000000, /* its attack was deflected; these are the bits of PL_STATUS_H_ATK_LAND and _FALL */
    PL_STATUS_KAKKU = 0x800000,   /* glides */
    PL_STATUS_H_ATK_LAND = 0x1000000, /* has landed from the heavy attack in the air */
    PL_STATUS_FALL = 0x2000000,   /* falls because the ground below it has ended, without a jump */
    PL_STATUS_JUMP_LAND = 0x4000000, /* lands after a jump or a flight */
    PL_STATUS_NO_GUARD = 0x8000000, /* cannot guard or dodge (bare hands, some special attacks) */
    PL_STATUS_WAIT = 0x10000000,  /* stands or runs */
    PL_STATUS_L_ATTACK = 0x20000000,
    PL_STATUS_L_ATTACK_BACK = 0x40000000, /* the recovery of the light attack */
    PL_STATUS_FREE = 0x80000000   /* stands, runs or guards; never tested */
};

/* cPl::dmStatus: the effect of a hit in this frame */
enum PL_DM_STATUS
{
    PL_DMST_HIKIYOSE = 0x1,  /* is pulled in */
    PL_DMST_HUTTOBI = 0x1,   /* or is knocked away */
    PL_DMST_DOWN = 0x2,      /* lies on the ground */
    PL_DMST_L = 0x4,         /* a light hit from the front */
    PL_DMST_PIYO = 0x8,      /* is stunned */
    PL_DMST_OKI = 0x10,      /* stands up again */
    PL_DMST_FALL = 0x20,     /* falls down */
    PL_DMST_FLY_BOUND = 0x40,
    PL_DMST_FLY = 0x80,
    PL_DMST_L_BACK = 0x100   /* a light hit from behind */
};

/* cPl::plFlag: flags that last longer than one frame */
enum PL_FLAG
{
    PLFLG_SP_COMBO = 0x1,  /* the cutscene before a super combo (cPl05) */
    PLFLG_GROUND = 0x2,    /* is on the ground, or on a horse */
    PLFLG_NO_RYUHA = 0x4,
    PLFLG_CAMERA = 0x8,    /* the camera sequence of a special attack is running */
    PLFLG_KABE = 0x10,     /* a wall blocks its way */
    PLFLG_OBA_HIT = 0x20,  /* is pushed by another body */
    PLFLG_CRITICAL = 0x40, /* this attack is a critical hit */
    PLFLG_UMA = 0x80,      /* is on a horse */
    PLFLG_ATK_UP = 0x100,  /* its attacks are stronger, by atkUpLevel (cPl03) */
    PLFLG_ARMOR = 0x200,   /* is protected by the pieces of armour of cPl10 and cPl11 (armorNum) */
    PLFLG_AIR = 0x400,     /* is in the air */
    PLFLG_PIYO = 0x800,    /* is stunned */
    PLFLG_UMA_RYUHA = 0x1000, /* its horse tramples everything for a while */
    PLFLG_UMA_SP = 0x2000,    /* the same, stronger and longer */
    PLFLG_EXP_ADD = 0x4000, /* more experience (ck_StatExpAdd()); nothing sets it, it is only cleared after expAddTime */
    PLFLG_COMBO_TIMER_STOP = 0x8000,
    PLFLG_UMA_NORIORI = 0x10000, /* is mounting or dismounting a horse */
    PLFLG_NO_WEP_ATTR = 0x20000, /* the weapon has no element */
    PLFLG_NO_UMA = 0x40000,      /* cannot mount a horse now */
    PLFLG_NO_REEL = 0x80000,     /* a hit does not interrupt it */
    PLFLG_FEVER = 0x100000,
    PLFLG_FEVER_2 = 0x200000,
    PLFLG_UMA_RIDE = 0x400000,  /* mounts a horse in this frame */
    PLFLG_ATK_START = 0x800000, /* the next attack is the first one of a combo */
    PLFLG_DEVIL = 0x1000000, /* double damage, triple combo count */
    PLFLG_EVENT = 0x2000000, /* controlled by an event (plEventFlagOn) */
    PLFLG_NO_DAMAGE = 0x4000000, /* only a super combo can harm it */
    PLFLG_FPS = 0x8000000    /* first-person view (cPl04) */
};

/* cPl::spStatFlag: temporary changes by a special attack (_SPSTAT_DATA) */
enum SP_STAT
{
    SP_STAT_DM = 0x1,       /* factor for the damage it takes */
    SP_STAT_DM_HALF = 0x2,  /* half damage; nothing sets it */
    SP_STAT_NO_DEFENCE = 0x4,
    SP_STAT_DEFENCE = 0x8,
    SP_STAT_ATK_HALF = 0x10,
    SP_STAT_ATK = 0x20,
    SP_STAT_SPEED = 0x80,   /* factor for its running speed */
    SP_STAT_HP_SUB = 0x100, /* loses health in every frame */
    SP_STAT_GAUGE_SUB = 0x200, /* loses gauge every frame; nothing sets it */
    SP_STAT_NO_HP_ADD = 0x400,
    SP_STAT_NO_JUMP = 0x800,
    SP_STAT_NO_KAIHI = 0x1000,
    SP_STAT_NO_GAUGE_ADD = 0x2000 /* attacks do not fill the gauge */
};

/* cPl::paramSkillFlg: nothing sets these flags */
enum PARAM_SKILL
{
    PARAM_SKILL_INVINCIBLE = 0x10,
    PARAM_SKILL_NO_DAMAGE = 0x20,
    PARAM_SKILL_NO_TARGET = 0x80, /* is never chosen as a target */
    PARAM_SKILL_HUTTOBI = 0x100   /* its attacks knock the enemies away */
};

/* cPl::ckPlFlagBits: the special attack that is running. Characters with additional bits define them in their headers. */
enum PL_CK
{
    PL_CK_RYUHA0 = 0x1,
    PL_CK_RYUHA1 = 0x2,
    PL_CK_RYUHA2 = 0x4,
    PL_CK_RYUHA3 = 0x8,
    PL_CK_RYUHA4 = 0x10,
    PL_CK_SP_COMBO = 0x20 /* cPl03 */
};

/* cPl::equipFlag: effects of the player's equipment */
enum PL_EQUIP_FLAG
{
    PL_EQUIPFLG_NO_FIRE = 0x1,
    PL_EQUIPFLG_NO_THUNDER = 0x2,
    PL_EQUIPFLG_NO_ICE = 0x4,
    PL_EQUIPFLG_NO_DARK = 0x8,
    PL_EQUIPFLG_FREE_GAUGE = 0x10,   /* the attacks do not use the gauge */
    PL_EQUIPFLG_NO_PIYO = 0x20,
    PL_EQUIPFLG_DM_GAUGE = 0x40,     /* a received hit fills the gauge three times as much */
    PL_EQUIPFLG_NO_HP_ADD = 0x80,
    PL_EQUIPFLG_NO_GUARD = 0x100,
    PL_EQUIPFLG_ONE_HIT = 0x200,     /* every hit that it receives is deadly */
    PL_EQUIPFLG_HP_GAUGE = 0x400,    /* the missing part of the gauge is taken from its health */
    PL_EQUIPFLG_CRITICAL = 0x800,
    PL_EQUIPFLG_BARE_HAND = 0x1000,  /* cPl08 fights without his weapon */
    PL_EQUIPFLG_FRIEND = 0x2000,     /* its attacks hit allies too, without harming them (ATK_FLAG_NO_FRIEND) */
    PL_EQUIPFLG_L2_STRONG = 0x4000,  /* the second attack of cPl03 is stronger and has a longer range */
    PL_EQUIPFLG_BIG_FIRE_SHOT = 0x8000, /* cPl13 fires the big fire shot */
    PL_EQUIPFLG_SHINGEN = 0x10000,    /* a voice cheers when its health is low (plEquip_Shingen) */
    PL_EQUIPFLG_MITUHIDE = 0x40000,   /* calls cEmGroupInfo::setKyoukouMituhide() repeatedly */
    PL_EQUIPFLG_TIME_LIMIT = 0x80000, /* a battle with a time limit */
    PL_EQUIPFLG_HAJIKI_DOUBLE = 0x100000, /* CPL_ATK_TYPE_GUARD_HAJIKI is twice as strong */
    PL_EQUIPFLG_COMBO_DOUBLE = 0x200000,
    PL_EQUIPFLG_TIME_START = 0x80000000 /* the time limit has not been set yet */
};

/* cPl::padTrg, cPl::padOn: the buttons by function */
enum PL_PAD
{
    PL_PAD_RYUHA0 = 0x1,
    PL_PAD_RYUHA1 = 0x2,
    PL_PAD_L_ATTACK = 0x4,
    PL_PAD_GUARD = 0x8,
    PL_PAD_JUMP = 0x10,
    PL_PAD_SP_COMBO = 0x20,
    PL_PAD_TAME = 0x40,
    PL_PAD_L2_ATTACK = 0x80
};

enum
{
    /* cPl::padBit */
    PL_PAD_BIT_L1 = 0x4,
    PL_PAD_BIT_R1 = 0x8,
    PL_PAD_BIT_ATTACK_2 = 0x10,
    PL_PAD_BIT_SPECIAL = 0x20,
    PL_PAD_BIT_JUMP = 0x40,
    PL_PAD_BIT_ATTACK = 0x80,
    PL_PAD_BIT_CAMERA = 0x403, /* a combination of three bits */
    PL_PAD_BIT_UP = 0x1000,
    PL_PAD_BIT_RIGHT = 0x2000,
    PL_PAD_BIT_DOWN = 0x4000,
    PL_PAD_BIT_LEFT = 0x8000,
    PL_PAD_BIT_MOVE = 0xF000
};

/* cPl::atkHitBit: what has happened during an action of the AI; set_AtkHit_Ck() tests one of them by its number */
enum PL_ATKHIT
{
    PL_ATKHIT_HIT = 0x1,       /* its attack has hit */
    PL_ATKHIT_PL_DOWN = 0x2,   /* the player is lying on the ground */
    PL_ATKHIT_PL_ATTACK = 0x4  /* the player attacks */
};

/* cPl::emplKind: the list that the AI follows */
enum PL_EMPL_KIND
{
    PL_EMPL_ATTACK,
    PL_EMPL_KAIHI,
    PL_EMPL_FLY_KAIHI
};

/* The flags of a sequence: what happens in this frame of a motion. */
enum PL_SEQ
{
    PL_SEQ_FOOT_R = 0x1,
    PL_SEQ_FOOT_L = 0x2,
    PL_SEQ_TURN_SLOW = 0x4, /* PL_STATUS_TURN_SLOW */
    PL_SEQ_NO_TURN = 0x8,   /* PL_STATUS_NO_TURN */
    PL_SEQ_ATK_R = 0x10,
    PL_SEQ_ATK_R_EFF = 0x20,
    PL_SEQ_AIR = 0x80,      /* counts as being in the air when hit */
    PL_SEQ_ATK_SE = 0x500,
    PL_SEQ_VOICE = 0x200,
    PL_SEQ_SHAKE = 0x800,
    PL_SEQ_CANCEL_NORM = 0x1000,
    PL_SEQ_CANCEL_ATK = 0x2000,
    PL_SEQ_ATK_L_EFF = 0x8000,
    PL_SEQ_ATK_L = 0x10000,
    PL_SEQ_LAND = 0x20000,
    PL_SEQ_DOWN = 0x40000,
    PL_SEQ_CLOTH_RESET = 0x80000, /* the cloth is reset */
    PL_SEQ_CANCEL_HIGH = 0x100000,
    PL_SEQ_NO_BUTTON = 0x200000,
    PL_SEQ_EFF = 0x1000000, /* triggers an effect or a sound of the motion */
    PL_SEQ_EFF_2 = 0x2000000, /* further triggers */
    PL_SEQ_EFF_3 = 0x4000000,
    PL_SEQ_WEP_HIDE = 0x8000000 /* the weapon is hidden */
};

/* The motions that all players have. Each step of a light attack has two: the attack and the recovery. */
enum PL_MOT
{
    PL_MOT_WAIT = 0,
    PL_MOT_RUN = 1,
    PL_MOT_JUMP_U = 2,
    PL_MOT_JUMP_D = 3,
    PL_MOT_JUMP_LAND = 4,
    PL_MOT_JUMP_U0 = 5,
    PL_MOT_GUARD = 6,
    PL_MOT_GUARDING = 7,
    PL_MOT_KAIHI_B = 8,
    PL_MOT_GUARD_HAJIKI = 10,
    PL_MOT_KAIHI_M = 11,
    PL_MOT_DM_12 = 12,
    PL_MOT_DM_13 = 13,
    PL_MOT_DM_14 = 14,
    PL_MOT_DM_BACK = 15,
    PL_MOT_HIKIYOSE = 16,
    PL_MOT_HIKIYOSE_LOOP = 17,
    PL_MOT_HUTTOBI = 16,
    PL_MOT_HUTTOBI_LOOP = 17,
    PL_MOT_HUTTOBI_LAND = 18,
    PL_MOT_BOUND = 19,
    PL_MOT_HUTTOBI_KAITEN = 21, /* the same, spinning around the axis of the body */
    PL_MOT_HUTTOBI_KAITEN_LOOP = 22,
    PL_MOT_HUTTOBI_KAITEN_LAND = 23,
    PL_MOT_ATK_HAJIKARE = 24,
    PL_MOT_PIYO = 25,
    PL_MOT_PIYO_END = 26,
    PL_MOT_DOWN_KAIHI = 27,
    PL_MOT_KAIHI_R = 28,
    PL_MOT_KAIHI_L = 29,
    PL_MOT_UTU_OKI = 30,
    PL_MOT_AO_OKI = 31,
    PL_MOT_DOWN = 32,
    PL_MOT_AO_DOWN = 33,
    PL_MOT_UTU_DOWN = 34,
    PL_MOT_L_ATTACK = 35,
    PL_MOT_L_ATTACK_BACK = 36,
    PL_MOT_L_ATTACK_2 = 37, /* the attacks of steps 2 to 8 */
    PL_MOT_L_ATTACK_3 = 39,
    PL_MOT_L_ATTACK_4 = 41,
    PL_MOT_L_ATTACK_5 = 43,
    PL_MOT_L_ATTACK_6 = 45,
    PL_MOT_L_ATTACK_7 = 47,
    PL_MOT_L_ATTACK_8 = 49,
    PL_MOT_KAKKU_U = 50,
    PL_MOT_KAKKU = 51,
    PL_MOT_KAKKU_LAND = 52,
    PL_MOT_H_ATTACK_JUMP = 71,
    PL_MOT_H_ATTACK_JUMP_LOOP = 72,
    PL_MOT_L_ATTACK_JUMP = 73, /* cPl01, 02, 03, 09 and 15 have three other motions here */
    PL_MOT_H_ATTACK_JUMP_LAND = 74,
    PL_MOT_UMA_RIDE = 75,
    PL_MOT_UMA_GETDOWN = 76,
    PL_MOT_UMA_WAIT = 77,
    PL_MOT_UMA_RUN = 78,
    PL_MOT_UMA_L_ATTACK = 79,
    PL_MOT_UMA_H_ATTACK = 80,
    PL_MOT_UMA_DAMAGE = 81,
    PL_MOT_UMA_BUTTOBI = 82,
    PL_MOT_UMA_STOP = 83,
    PL_MOT_DIE = 95,
    PL_MOT_TAME = 97,
    PL_MOT_FLY = 103,
    PL_MOT_FLY_BOUND = 104,
    PL_MOT_SP_COMBO = 110 /* the first motion of the super combo */
};

/* The sounds that every player requests by number (cPl::plSeReq2D, plSeReq3D), named after the moment when they are played. */
enum PL_SE
{
    /* PL_SE_BANK_PL */
    PL_SE_H_ATTACK_JUMP = 2, /* the heavy attack in the air starts to fall: played together with 45 */
    PL_SE_H_ATTACK_LAND = 4,
    PL_SE_GAUGE_FULL = 30,
    PL_SE_JUMP = 31,
    PL_SE_UMA_RIDE = 32,
    PL_SE_UMA_BUTTOBI = 33, /* thrown off the horse */
    PL_SE_L_ATTACK_JUMP = 44,
    PL_SE_H_ATTACK_JUMP_2 = 45,
    PL_SE_GUARD = 48,
    PL_SE_GUARDING = 49,    /* a hit is guarded */
    PL_SE_ATK_HAJIKARE = 50,
    PL_SE_GUARD_HAJIKI = 51,
    PL_SE_BLOWN = 58,       /* pulled in, launched or knocked away */
    PL_SE_PIYO = 61,
    PL_SE_GET_ITEM = 62,
    PL_SE_GET_WEAPON = 63,  /* also for rare items */
    /* PL_SE_BANK_CORE */
    CORE_SE_GAUGE_FULL = 10,
    CORE_SE_SP_START = 12,  /* a super combo starts; also when the player is revived */
    CORE_SE_MORIBUND = 34,  /* repeated while the health is low */
    /* PL_SE_BANK_PLCOM */
    PLCOM_SE_KAIHI = 1,
    PLCOM_SE_JUMP = 2,
    PLCOM_SE_GUARDING = 3,  /* a hit is blocked: by a guard on either side, or a projectile that hits LORD_TADAKATSU */
    PLCOM_SE_GUARD = 4,
    PLCOM_SE_HIT = 50,
    PLCOM_SE_GUARD_YUKIMURA = 180, /* while he guards, every 9 frames */
    PLCOM_SE_GUARD_HAJIKI = 186,
    PLCOM_SE_TAME = 189,
    /* PL_SE_BANK_PLEMCOM */
    PLEMCOM_SE_UMA_ATTACK = 39,
    /* cPl::plEmBankNo of PL_ID_MECHA */
    MECHA_SE_LAND = 12,
    MECHA_SE_DOWN = 13,
    MECHA_SE_KAIHI = 15
};

/* plCameraReq(): the camera sequences of the super combo */
enum PL_CAMERA
{
    PL_CAMERA_SP_COMBO_START = 14, /* only cPl06, cPl09 and cPl14 */
    PL_CAMERA_SP_COMBO = 15
};

enum
{
    RYUHA_MAX = 10,    /* the special attacks of a character */
    RYUHA_USE_MAX = 2, /* the special attacks that are equipped */
    RYUHA_NONE = 0xFF, /* an empty place for one */
    HP_MORIBUND = 5000 /* with less than this the player is nearly dead: ck_Moribund(), PL_EQUIPFLG_SHINGEN */
};

/* The voices of a character (cVoice::playVoice). */
enum PL_VOICE
{
    PL_VOICE_SP_COMBO = 3,  /* the first voice of the super combo */
    PL_VOICE_SP_COMBO_2 = 4 /* the second voice of the super combo */
};

/* cPl::padVibReq: the function of cVib to call */
enum PL_VIB
{
    PL_VIB_0,
    PL_VIB_1,
    PL_VIB_2,
    PL_VIB_FADE,
    PL_VIB_DATA,
    PL_VIB_STOP
};

/* cPl::kaihiDir: the direction in which the AI dodges */
enum PL_KAIHI_DIR
{
    PL_KAIHI_L = 1,
    PL_KAIHI_R = 2,
    PL_KAIHI_M = 4,
    PL_KAIHI_B = 8,
    PL_KAIHI_DM = 0x80 /* escape from a hit that it has received */
};

/* The action that the player requests (cPl::getPlPadStat). */
enum PL_PAD_STAT
{
    PL_PAD_STAT_NONE,
    PL_PAD_STAT_RUN,
    PL_PAD_STAT_JUMP,
    PL_PAD_STAT_GUARD,
    PL_PAD_STAT_L_ATTACK,
    PL_PAD_STAT_RYUHA0,
    PL_PAD_STAT_RYUHA1,
    PL_PAD_STAT_SP_COMBO,
    PL_PAD_STAT_KAIHI,
    PL_PAD_STAT_DOWN_KAIHI, /* escape while being knocked away */
    PL_PAD_STAT_TAME,
    PL_PAD_STAT_L2_ATTACK
};

/* cPl::rno0 and cPlWep::rno0 */
enum PL_RNO0
{
    PL_RNO0_INIT = 0,
    PL_RNO0_MOVE = 1,
    PL_RNO0_SCENARIO = 2
};

/* cPl::rno1: the states of r0_move() */
enum PL_RNO1
{
    PL_RNO1_WAIT = 0,
    PL_RNO1_RUN = 1,
    PL_RNO1_GUARD_LOOP = 2,
    PL_RNO1_GUARDING = 3,
    PL_RNO1_GUARD_HAJIKI = 4,
    PL_RNO1_ATK_HAJIKARE = 5,
    PL_RNO1_JUMP_READY = 6,
    PL_RNO1_JUMP_U = 7,
    PL_RNO1_JUMP_D = 8,
    PL_RNO1_JUMP_LAND = 9,
    PL_RNO1_KAIHI = 10,
    PL_RNO1_DOWN_KAIHI = 11,
    PL_RNO1_KAKKU = 12,
    PL_RNO1_KAKKU_LAND = 13,
    PL_RNO1_TAME = 14,
    PL_RNO1_L_ATTACK = 15,
    PL_RNO1_L_ATTACK_BACK = 16,
    PL_RNO1_L_ATTACK_JUMP = 17,
    PL_RNO1_H_ATTACK_JUMP = 18,
    PL_RNO1_RYUHA0 = 19,
    PL_RNO1_RYUHA1 = 20,
    PL_RNO1_RYUHA2 = 21,
    PL_RNO1_RYUHA3 = 22,
    PL_RNO1_RYUHA4 = 23,
    PL_RNO1_RYUHA5 = 24,
    PL_RNO1_RYUHA6 = 25,
    PL_RNO1_RYUHA7 = 26,
    PL_RNO1_RYUHA8 = 27,
    PL_RNO1_RYUHA9 = 28,
    PL_RNO1_L2_ATTACK = 29,
    PL_RNO1_L2_ATTACK_BACK = 30,
    PL_RNO1_SP_PREPARE = 31,
    PL_RNO1_SP_COMBO = 32,
    PL_RNO1_L_ATTACK_KAKKU = 33,
    PL_RNO1_H_ATTACK_KAKKU = 34,
    PL_RNO1_L_DAMAGE = 35,
    PL_RNO1_HIKIYOSE = 36,
    PL_RNO1_FLY_DAMAGE = 37,
    PL_RNO1_FLY_BOUND_DAMAGE = 38,
    PL_RNO1_DOWN_DAMAGE = 39,
    PL_RNO1_UTU_DOWN_DAMAGE = 40,
    PL_RNO1_AO_DOWN_DAMAGE = 41,
    PL_RNO1_HUTTOBI_DAMAGE = 42,
    PL_RNO1_UTU_OKI_DAMAGE = 43,
    PL_RNO1_AO_OKI_DAMAGE = 44,
    PL_RNO1_PIYO = 45,
    PL_RNO1_UKI_AO_START_DAMAGE = 46,
    PL_RNO1_UKI_AO_LOOP_DAMAGE = 47,
    PL_RNO1_UKI_AO_KAITEN_DAMAGE = 48,
    PL_RNO1_KABE_DWON_DAMAGE = 49,
    PL_RNO1_BOUND_DAMAGE = 50,
    PL_RNO1_SIBIRE_DAMAGE = 51,
    PL_RNO1_UMA_RIDE = 52,
    PL_RNO1_UMA_GETDOWN = 53,
    PL_RNO1_UMA_WAIT = 54,
    PL_RNO1_UMA_RUN = 55,
    PL_RNO1_UMA_STOP = 56,
    PL_RNO1_UMA_L_ATTACK = 57,
    PL_RNO1_UMA_H_ATTACK = 58,
    PL_RNO1_UMA_DAMAGE = 59,
    PL_RNO1_UMA_BUTTOBI = 60,
    PL_RNO1_UMA_RUN_START = 61,
    PL_RNO1_DIE = 62,
    PL_RNO1_FLY_DIE = 63,
    PL_RNO1_EVENT = 64
};

/* The joints of a player; the first 21 are the same in all 22 models (cPl::jntNo, CPL_JNT_TBL), but in
   those of cPl06, cPl14 and cPl20 the left hand belongs to the torso, not to the wrist. A model looks along +z, its right
   side is at -x. From 21 on each model has its own, for clothes and hair. */
enum
{
    PL_PARTS_ROOT = 0,
    PL_PARTS_TORSO = 1, /* above the waist: the parent of the arms and the neck */
    PL_PARTS_NECK = 2,
    PL_PARTS_HEAD = 3,
    PL_PARTS_COLLARBONE_R = 4,
    PL_PARTS_SHOULDER_R = 5,
    PL_PARTS_ELBOW_R = 6,
    PL_PARTS_WRIST_R = 7,
    PL_PARTS_HAND_R = 8, /* the weapon is attached here */
    PL_PARTS_COLLARBONE_L = 9,
    PL_PARTS_SHOULDER_L = 10,
    PL_PARTS_ELBOW_L = 11,
    PL_PARTS_WRIST_L = 12,
    PL_PARTS_HAND_L = 13,
    PL_PARTS_PELVIS = 14,
    PL_PARTS_HIP_R = 15,
    PL_PARTS_KNEE_R = 16,
    PL_PARTS_FOOT_R = 17, /* the ankle */
    PL_PARTS_HIP_L = 18,
    PL_PARTS_KNEE_L = 19,
    PL_PARTS_FOOT_L = 20
};

/* The initial values of a player. */
struct _PLAYER_PARAM
{
    enum
    {
        LEVEL_MAX = 20
    };
    struct LEVEL
    {
        int hp;             /* 0x00 */
        int comboStockMax;  /* 0x04: cPl::maxSuperComboGaugeStock */
        int exp;            /* 0x08: experience needed for the next level */
        int ryuhaNum;       /* 0x0C: number of special attacks at this level */
    };

    LEVEL level[LEVEL_MAX]; /* 0x000 */
    int superComboGaugeMax; /* 0x140 */
    int atkPower;           /* 0x144 */
    int defPower;           /* 0x148 */
    int attr;               /* 0x14C */
    int powerType;          /* 0x150 */
    f32 jumpSpeed;          /* 0x154: this and the next two are multiplied by 10 */
    f32 jumpAddSpeed;       /* 0x158: cPl::gravityDef */
    f32 height;             /* 0x15C */
    /* size 0x160 or more */
};

/* One attack of a player. */
struct PL_ATTACK_SKILL
{
    int field_0x00; /* 0x00: not used */
    u8 field_0x04;  /* 0x04: not used */
    u8 useGauge;  /* 0x05: gauge cost, in percent */
    u8 useAttr;   /* 0x06: 1 = has the element of the player's weapon */
    u8 field_0x07; /* 0x07: padding */
    f32 power[8]; /* 0x08: for each step */
    s16 basaraUpTime[6]; /* 0x28 */
}; /* size 0x34 */

/* The attack file of a character. */
struct _PLAYER_SKILL
{
    PL_ATTACK_SKILL attack[21]; /* 0x000: by cPl::CPL_ATK_TYPE */
    u8 field_0x444[4];          /* 0x444: not used */
}; /* size 0x448 */

/* The bonus of a weapon; a file contains one entry for each kind (cPl::setWepParam). */
struct WEP_PARAM
{
    int atkPower;     /* 0x00: this and the next one for level 0; a weapon starts with level 1 */
    int defPower;     /* 0x04 */
    int attr;         /* 0x08 */
    int criticalRate; /* 0x0C */
    int atkGrow;      /* 0x10: increase per level */
    int defGrow;      /* 0x14 */
}; /* size 0x18 */

/* The camera sequences in the file of a player. */
struct PL_CAMERA_FILE
{
    u8 field_0x00[8]; /* 0x00: not used */
    u32 offset[1]; /* 0x08: offset of each sequence */
};

/* The player, and the same characters as enemies and allies (check_EmPl()).
   Words in the names: ryuha = a special attack; kaihi = dodge; hajiki = parry, deflect; kakku = glide; tame = charge up;
   uma = horse; piyo = stunned; huttobi = knocked away; hikiyose = pulled in; utu, ao = face down, face up; oki = get up;
   gaman = withstand a hit without flinching; zanzou = the trail of a weapon; tokusyu = a special movement;
   tobi = projectile; kabe = wall.
   A state (r1_...) is divided into parts by rno2. Most parts come in pairs: the first one starts a motion and continues
   with the second one, which runs every frame until the motion ends. The comment after a case describes the part; a number
   in it, such as "button held = 2", is the next value of rno2. */
class cPl : public cEnemyHuman
{
public:
    /* The active part of the weapon: 0 to 13 as in CPL_ATK_TYPE. */
    enum ATTACK_POS_SCALE_TYPE
    {
        ATTACK_POS_SCALE_TYPE_L,
        ATTACK_POS_SCALE_TYPE_JUMP_L,
        ATTACK_POS_SCALE_TYPE_JUMP_H,
        ATTACK_POS_SCALE_TYPE_RYUHA0,
        ATTACK_POS_SCALE_TYPE_RYUHA1,
        ATTACK_POS_SCALE_TYPE_RYUHA2,
        ATTACK_POS_SCALE_TYPE_RYUHA3,
        ATTACK_POS_SCALE_TYPE_RYUHA4,
        ATTACK_POS_SCALE_TYPE_RYUHA5,
        ATTACK_POS_SCALE_TYPE_RYUHA6,
        ATTACK_POS_SCALE_TYPE_RYUHA7,
        ATTACK_POS_SCALE_TYPE_RYUHA8,
        ATTACK_POS_SCALE_TYPE_RYUHA9,
        ATTACK_POS_SCALE_TYPE_SP,
        ATTACK_POS_SCALE_TYPE_L2 = 15 /* only cPl03 */
    };

    enum CPL_ATK_TYPE
    {
        CPL_ATK_TYPE_L,          /* the light attack */
        CPL_ATK_TYPE_JUMP_L,     /* the light attack in the air */
        CPL_ATK_TYPE_JUMP_H,     /* the heavy attack in the air */
        CPL_ATK_TYPE_RYUHA0,     /* the special attacks 0 to 9 */
        CPL_ATK_TYPE_RYUHA1,
        CPL_ATK_TYPE_RYUHA2,
        CPL_ATK_TYPE_RYUHA3,
        CPL_ATK_TYPE_RYUHA4,
        CPL_ATK_TYPE_RYUHA5,
        CPL_ATK_TYPE_RYUHA6,
        CPL_ATK_TYPE_RYUHA7,
        CPL_ATK_TYPE_RYUHA8,
        CPL_ATK_TYPE_RYUHA9,
        CPL_ATK_TYPE_SP,         /* the super combo */
        CPL_ATK_TYPE_GUARD_HAJIKI, /* the deflecting attack of a perfect guard */
        CPL_ATK_TYPE_UMA,        /* on horseback */
        CPL_ATK_TYPE_FIRE_SHOT,  /* only cPl13 */
        CPL_ATK_TYPE_L2,         /* the second attack */
        CPL_ATK_TYPE_ROKU_RENDA, /* only cPl01: its second attack in the state CK_ROKU */
        CPL_ATK_TYPE_NONE = 19,
        CPL_ATK_TYPE_MAX
    };

    enum
    {
        WEP_MAX = 10,
        WEP_NONE = 0xFFFF, /* instead of the eEmId of a weapon */
        PL_KIND_MAX = 22,
        WEP_KIND_MAX = 6,
        EVT_MOT_MAX = 8,
        COMBO_MAX = 99999,
        ATTACK_STEP_MAX = 8 /* steps of an attack */
    };

    /* A sound of the player. */
    struct HIT_SE
    {
        int bank; /* 0x0: PL_SE_BANK */
        int no;   /* 0x4 */
    };

    enum PL_SE_BANK
    {
        PL_SE_BANK_PL,       /* the voice */
        PL_SE_BANK_USERYUHA, /* the current special attack */
        PL_SE_BANK_RYUHA0,
        PL_SE_BANK_RYUHA1,
        PL_SE_BANK_WEP,
        PL_SE_BANK_CORE,     /* always loaded */
        PL_SE_BANK_PLCOM,    /* shared by all players */
        PL_SE_BANK_PLEMCOM
    };

    /* cPl::jntNo: maps each of these to a PL_PARTS */
    enum CPL_JNT_TBL
    {
        CPL_JNT_TBL_HAND_R,
        CPL_JNT_TBL_HAND_L,
        CPL_JNT_TBL_FOOT_L,
        CPL_JNT_TBL_FOOT_R,
        CPL_JNT_TBL_ROOT,
        CPL_JNT_TBL_KNEE_L,
        CPL_JNT_TBL_KNEE_R,
        CPL_JNT_TBL_ELBOW_L,
        CPL_JNT_TBL_ELBOW_R,
        CPL_JNT_TBL_WRIST_L,
        CPL_JNT_TBL_WRIST_R,
        CPL_JNT_TBL_HEAD,
        CPL_JNT_TBL_TORSO,
        CPL_JNT_TBL_MAX
    };

    struct _SPSTAT_DATA
    {
        int stat; /* 0x00: SP_STAT, 0 = end of the list */
        f32 num;  /* 0x04: value of the change */
    };

    cPl();
    virtual ~cPl();
    void setPlParam(u32 level, _PLAYER_PARAM &param);
    void setPlSkill(_PLAYER_SKILL *skill);
    void set_Pl_init();
    void set_EmPl_init();
    void commonInitialize();
    virtual void r0_init() = 0;
    virtual void EmPl_Only_Initialize();
    void set_Pl_SE();
    virtual void Main();
    void plDataProc();
    void commonRelease();
    virtual void r0_move();
    virtual void sub_move();
    void guard_loop_main();
    void r1_Kakku();
    void r1_KakkuLand();
    void r1_umaRide();
    void r1_umaGetdown();
    void r1_umaWait();
    void r1_umaRun();
    void r1_umaStop();
    void r1_umalAttack();
    void r1_umahAttack();
    void r1_umaDamage();
    void r1_umaButtobi();
    void r1_umaRunStart();
    void set_umaNextAct();
    void plUmaChgAct();
    void plUmaCheck();
    void r1_event();
    void r0_scenario();
    void WepRelease();
    void SetWepParent();
    void Settokusyu_trans(f32 *move, f32 *turn);
    void Settokusyu_flag(u8 flag);
    void setWepParam();
    void get_CreateWepData(u16 &no, u16 &no2, u8 &isEmPl);
    void plCameraLoad();
    void plCameraReq(u32 no, u8 kind);
    void plGuardTimerCalc();
    void plRyuhaTimeCalc();
    void plComboCalc();
    void plModeCheck();
    void plVitalCalc();
    int ck_DarkWepHpDown();
    void hpAddDarkWepHit(int add);
    void plGaugeCalc();
    void plFeverCalc();
    void plFeverStart();
    void SpStat_data_clear();
    void plEquipDataSet();
    int get_PlId();
    void umaQuickStart();
    void umaQuickReStart();
    void umaQuickEnd();
    void setPlPadData();
    void set_eventMotionData(void *motionData, void *sequence, u8 *no, u8 *loopNum, u8 num, u32 fileCode);
    void get_plNullMove(f32 *move, f32 *turn);
    void dmLandEffSet();
    void plEquip_Proc();
    void plEventFlagOn();
    int getPlPadStatUma(u32 *seq);
    virtual void Dm_ck();
    void fly_dm_moveY_set();
    int ckInvincible();
    void invincibleMove();
    f32 calcDefencePower();
    void resetWepMove();
    int motFramePassCheck(f32 frame);
    void superComboStartCheck();
    int spCheck();
    int spDown(u32 percent);
    int spDownCk(u32 percent);
    int ck_ryuhaStart(u8 idx);
    int ck_ryuhaStartSub(u8 idx);
    int spAdd(int num);
    int spSub(int num, u8 useHp);
    void hpAdd(int num);
    void hpSub(int num);
    void setSuperComboEnv();
    void resetSuperComboEnv();
    void setAttackHitEm(cEnemy *em);
    void setDamageEff();
    void setWepZanzouEff(u8 no);
    void setWepAtkSe(u32 seq);
    f32 Ang_mult_late(f32 to, f32 from, f32 rate);
    void resetEvtCam();
    void setCamParam(f32 a, f32 b, f32 c, f32 d, f32 e);
    void getItem(u8 num);
    void setWarpPos(f32 dist, f32, f32 r, MTX from, MTX out);
    int ck_PlFlag(u32 bit);
    void set_plAtkWork(ATK_CK_WORK *work, f32 range, CPL_ATK_TYPE type, int step, u8 hitSe);
    int plAtkCk(ATK_CK_WORK *work, f32 *start, f32 *end);
    int pl_AttackCk(ATK_CK_WORK *work, f32 range, f32 *start, f32 *end, CPL_ATK_TYPE type, int step, u8 hitSe);
    int getAtkKind();
    int getAtkKindSub(CPL_ATK_TYPE type, int step);
    int getAtkAttr();
    int getAtkAttrSub(CPL_ATK_TYPE type);
    int getAtkFlag();
    int getAtkFlagSub(CPL_ATK_TYPE type, int step);
    void calcAttackAttr(u8 *attr);
    void calcAttackAttrSub(u8 *attr, CPL_ATK_TYPE type);
    f32 calcAttackPower(u8 *attr);
    f32 calcAttackPowerSub(u8 *attr, CPL_ATK_TYPE type, int step);
    void plSeReq3D(u8 bank, u32 no, f32 *p);
    void plSeReq2D(u8 bank, u32 no, int kind, f32 *p);
    int get_plSeBankNo(u8 bank);
    int change_plEmSeCode(u8 bank, u32 no);
    void seqSEChk();
    void getlAttackHitCode(s8 step, u32 rnd, u8 kind, u32 *bank, u32 *no);
    int getlAttackHitCodeOffset(s8 step, u32 rnd);
    void getl2AttackHitCode(s8 step, u32 *bank, u32 *no);
    void getRyuhaHitCode(u8 ryuha, s8 step, u32 *bank, u32 *no);
    void getSpHitCode(s8 step, u32 *bank, u32 *no);
    void setHitSe();
    void blur_set_KARI();
    void blur_move_KARI();
    void setSpComboLight(u8 dark, int time);
    void retSpComboLight(int time);
    void padVibReq(u8 kind, u32 time, u32 delay, u32 power, u32 from, u32 to, u8 *data);
    int ck_Moribund();
    void setlAtkStep();
    void pl_to_normal();
    void dm_to_normal();
    void addExp(int num);
    void plResurrect();
    void plPiyoCk();
    void plDmCancelActionCk();
    void addComboCounter(u32 num, u32 damage, u32 basaraUp);
    void set_wepAtkAdj(ATTACK_POS_SCALE_TYPE type);
    void set_SpStatData(_SPSTAT_DATA *data);
    void set_SpStatData_1(u32 stat, f32 num);
    void setNowAct(u32 no, EMPL_ACTION **tbl);
    void resetEmplActTblNo();
    void addEmplActTblNo();
    int getMyIfEnd(u16 no);
    int getMyIfElse(u16 no);
    int getEmplActTblNo();
    void eplAlgLoad();
    virtual void moveBasaraUpTimer();
    void plRevival();
    virtual void kageDispSet(u8 on);
    void plGamanClear();
    void plSpComboEndProc();
    void plRyuhaGaugeDown(u8 idx);
    u8 get_ryuhaIdx(u8 no);
    int get_RyuhaBatton(u8 no);
    int ck_ComboTimerStop();
    u32 get_addComboCounter();
    void seqFootEffect(u32 seq);
    void seqLandEffect(u32 seq);
    void seqDownEffect(u32 seq);
    void seqRotControl(u32 seq);
    void seqCallCamVibe(u32 seq);
    void seqAtkRBitChk(u32 seq);
    void seqAtkLBitChk(u32 seq);
    int seqCallAtkREffChk(u32 seq);
    int seqCallAtkLEffChk(u32 seq);
    int seqCallWepAtkSeChk(u32 seq);
    int seqCallPlAtkVoiceChk(u32 seq);
    int seqIsMotCancelableByAtk(u32 seq); /* a slip: the light attacks call it twice in one condition, instead of also calling ...ByNorm */
    int seqIsMotCancelableByNorm(u32 seq);
    int seqIsMotHighLankCancel(u32 seq);
    int seqNoButtonChk(u32 seq);
    void plFootEffSet(CPL_JNT_TBL jnt, cEFF_SYSTEM::EFF_KIND kind, u8 group);
    void plFootSEReq(u32 foot);
    void plSEGroundReq(u32 no);
    void moveXZ(VEC &speed, VEC &turn);
    void moveY();
    void moveY_jumpU();
    int moveY_jumpU_sub();
    void moveY_Ceil_proc(u32 *poly);
    void moveY_jumpD();
    int moveY_jumpD_sub();
    void moveY_ground();
    void moveY_ground_to_jumpD(f32 y);
    void moveY_noride_proc(u32 *poly);
    void setJump();
    virtual void plCk() {}
    int get_jntNo(CPL_JNT_TBL no) { return jntNo[no]; }
    int get_defaultWepNum() { return defaultWepNum; }
    cPlWep **get_pPlWep() { return plWep; }
    void resetAttackStep()
    {
        attackStep = 0;
        nowAttackType = CPL_ATK_TYPE_NONE;
        preAttackType = CPL_ATK_TYPE_NONE;
    }
    void setAttackType(CPL_ATK_TYPE attackType)
    {
        preAttackType = nowAttackType;
        nowAttackType = attackType;
    }
    int get_nowAttackType() { return nowAttackType; }
    int get_preAttackType() { return preAttackType; }
    int getAttackKind(CPL_ATK_TYPE type, u32 step) { return attackKind[type][step]; }
    int get_attackStep() { return attackStep; }
    void plPadInputClear()
    {
        padTrg = 0;
        padOn = 0;
        padOnAll = 0;
    }
    int get_comboTimer() { return comboTimer; }
    u32 get_nowComboCounter() { return comboCounter; }
    int get_preComboCounter() { return preComboCounter; }
    u32 get_nowEmDieCounter() { return emDieCounter; }
    u32 get_preEmDieCounter() { return preEmDieCounter; }
    void add_EmDieCounter() { addEmDieCounter++; }
    int get_AddEmDieCounter() { return addEmDieCounter; }
    int get_nowGetItemNum() { return nowGetItemNum; }
    int get_preGetItemNum() { return preGetItemNum; }
    void add_GetItemNum() { addGetItemNum++; }
    int get_nowGetItemRareNum() { return nowGetItemRareNum; }
    int get_preGetItemRareNum() { return preGetItemRareNum; }
    void add_GetItemRareNum() { addGetItemRareNum++; }
    int get_Exp() { return exp; }
    void addSPComboCounter(u32 num) { addSPComboNum += num; }
    int get_addSPComboCounter() { return addSPComboNum; }
    void addSuperComboGauge(u32 num) { addSuperComboGaugeNum += num; }
    u32 get_superComboGauge() { return superComboGauge; }
    u32 get_oldSuperComboGauge() { return oldSuperComboGauge; }
    u32 get_maxSuperComboGauge() { return maxSuperComboGauge; }
    u32 get_superComboGaugeStock() { return superComboGaugeStock; }
    u32 get_preSuperComboGaugeStock() { return preSuperComboGaugeStock; }
    int get_maxSuperComboGaugeStock() { return maxSuperComboGaugeStock; }
    f32 get_atkBasePower() { return atkBasePower; }
    f32 get_atkBasePowerRate() { return atkBasePowerRate; }
    f32 get_atkWepPower() { return atkWepPower; }
    u16 get_motStopTimer() { return motStopTimer; }
    void set_motStopTimer(u32 time) { motStopTimer = time; }
    f32 getHpRate() { return (f32)hp / (f32)initHp; }
    f32 *get_attackHitEmData() { return attackHitEmData; }
    int get_paramSkillFlg() { return paramSkillFlg; }
    /* Returns the selected one of the two special attacks, or the other one. */
    u8 get_ryuhaNo(int now)
    {
        if (now == 1)
            return ryuhaNo[ryuhaSel];
        return ryuhaNo[(s8)(ryuhaSel ^ 1)];
    }
    u8 get_preRyuhaNo() { return ryuhaNo[preRyuhaIdx]; }
    u8 get_ryuhaNoIdx(u8 no) { return ryuhaNo[no]; }
    u8 get_ryuhaNum() { return ryuhaNum; }
    int isRyuhaNow() { return plStatus & PL_STATUS_RYUHA; }
    int isRyuhaPre() { return plStatusOld & PL_STATUS_RYUHA; }
    int isSpCombo()
    {
        if ((plFlag & PLFLG_SP_COMBO) || (plStatus & PL_STATUS_SP_COMBO))
            return 1;
        return 0;
    }
    u8 get_useryuhaIdx() { return useryuhaIdx; }
    u8 get_lastRyuhaNo() { return ryuhaNo[useryuhaIdx]; }
    void set_plBankNo(u32 no) { plBankNo = no; }
    void set_ryuha0BankNo(u32 no) { ryuhaBankNo[0] = no; }
    void set_ryuha1BankNo(u32 no) { ryuhaBankNo[1] = no; }
    void set_wepBankNo(u32 no) { wepBankNo = no; }
    void set_plEmBankNo(u32 no) { plEmBankNo = no; }
    void set_plCoreBankNo(u32 no) { plCoreBankNo = no; }
    void set_plplComBankNo(u32 no) { plplComBankNo = no; }
    void set_plemComBankNo(u32 no) { plemComBankNo = no; }
    u32 get_plBankNo() { return plBankNo; }
    u32 get_ryuha0BankNo() { return ryuhaBankNo[0]; }
    u32 get_ryuha1BankNo() { return ryuhaBankNo[1]; }
    u32 get_wepBankNo() { return wepBankNo; }
    u32 get_plEmBankNo() { return plEmBankNo; }
    u32 get_useryuhaBankNo() { return ryuhaBankNo[useryuhaIdx]; }
    u32 get_plCoreBankNo() { return plCoreBankNo; }
    u32 get_plplComBankNo() { return plplComBankNo; }
    u32 get_plemComBankNo() { return plemComBankNo; }
    u32 get_ryuhaBankNo2(u8 no)
    {
        for (u16 i = 0; i < RYUHA_USE_MAX; i++) {
            if (no == ryuhaNo[i])
                return ryuhaBankNo[i];
        }
        return 0xFFFFFFFF;
    }
    bool ck_StatExpAdd()
    {
        if (plFlag & PLFLG_EXP_ADD)
            return true;
        return false;
    }
    int get_plEventFileCode() { return plEventFileCode; }
    f32 get_kabe_r() { return kabe_r; }
    f32 get_atari_r() { return atari_r; }
    void set_WepKind(u8 kind) { wepKind = kind; }
    void set_WepLevel(u8 level) { wepLevel = level; }
    u8 get_WepKind() { return wepKind; }
    u8 get_WepLevel() { return wepLevel; }
    void set_PlKind(u16 kind) { plKind = kind; }
    u16 get_PlKind() { return plKind; }
    u8 getPlPowerType() { return plPowerType; }
    virtual void evtReturn()
    {
        rno0 = PL_RNO0_MOVE;
        rno1 = PL_RNO1_WAIT;
        rno2 = 0;
    }
    virtual void evtStart()
    {
        rno2 = 0;
        rno1 = PL_RNO1_EVENT;
    }
    virtual void seqEffCallAll(u32 seq)
    {
        seqFootEffect(seq);
        seqLandEffect(seq);
        seqDownEffect(seq);
    }
    virtual int Pl_Keyck_run();
    virtual int Pl_Keyck_jumpU();
    virtual int Pl_Keyck_jumpD();
    virtual int getPl_Keyck_kaihi();
    virtual void pl_kaihi_move();
    virtual int Pl_Keyck_down_kaihi();
    virtual void checkPadChangeAction(u32 *seq);
    virtual void setDefaultWepAttack(u8 no);
    virtual int getPlPadStat(u32 *seq);
    virtual void parts_rot_proc();
    virtual void r1_wait();
    virtual void r1_run();
    virtual void r1_guardLoop();
    virtual void r1_guarding();
    virtual void r1_guarding_end_ck();
    virtual void r1_guard_hajiki();
    virtual void r1_atk_hajikare();
    virtual void r1_jumpReady();
    virtual void r1_jumpU();
    virtual void r1_jumpD();
    virtual void r1_jumpLand();
    virtual void r1_kaihi();
    virtual void r1_down_kaihi();
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_Attack_ryuha_jyunbi();
    virtual void r1_Attack_ryuha0();
    virtual void r1_Attack_ryuha1();
    virtual void r1_Attack_ryuha2();
    virtual void r1_Attack_ryuha3();
    virtual void r1_Attack_ryuha4();
    virtual void r1_Attack_ryuha5();
    virtual void r1_Attack_ryuha6();
    virtual void r1_Attack_ryuha7();
    virtual void r1_Attack_ryuha8();
    virtual void r1_Attack_ryuha9();
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump();
    virtual int r1_hAttackJump_sub();
    virtual void r1_lAttackKakku();
    virtual void r1_hAttackKakku();
    virtual void r1_spPrepare();
    virtual void r1_spCombo();
    virtual void r1_Hikiyose();
    virtual void r1_lDamage();
    virtual void r1_huttobiDamage();
    virtual void r1_DownDamage();
    virtual void r1_UtuDownDamage();
    virtual void r1_AoDownDamage();
    virtual void r1_utu_okiDamage();
    virtual void r1_ao_okiDamage();
    virtual void r1_piyo_Damage();
    virtual void r1_uki_ao_start_Damage();
    virtual void r1_uki_ao_loop_Damage();
    virtual void r1_uki_ao_kaiten_Damage();
    virtual void r1_kabe_dwon_Damage();
    virtual void r1_bound_Damage();
    virtual void r1_flyDamage();
    virtual void r1_flyBoundDamage();
    virtual void r1_sibireDamage();
    virtual void r1_Tame();
    virtual void r1_Die();
    virtual void r1_fly_Die();
    virtual void r1_l2Attack();
    virtual void r1_l2AttackBack();
    virtual void seqFreeChk(u32);
    u8 getPlAttr() { return plAttr; }
    bool check_nowDamage() { return nowDamage != 0; }
    int get_eqAddExp() { return eqAddExp; }
    void setEmPlAtkTblNo(s8 no)
    {
        atkTblNo = no;
        setNowAct(0, atkTbl[no]);
    }
    virtual int get_wait_motNo() { return PL_MOT_WAIT; }
    virtual int get_run_motNo() { return PL_MOT_RUN; }
    virtual int get_jumpU_motNo() { return PL_MOT_JUMP_U; }
    virtual int get_jumpD_motNo() { return PL_MOT_JUMP_D; }
    virtual int get_jumpLand_motNo() { return PL_MOT_JUMP_LAND; }
    virtual int get_jumpU0_motNo() { return PL_MOT_JUMP_U0; }
    virtual int plJumpMotCk()
    {
        int ret = 1;
        if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_JUMP_U || motion.motion[MOTION_HALF_0].motionNo == PL_MOT_JUMP_D)
            ret = 0;
        return ret;
    }
    virtual void jumpRateSet()
    {
        speedY = jumpSpeed;
        gravity = gravityDef;
    }
    virtual void CreateWeapon() = 0;
    virtual int plPiyoGachaCk();
    virtual void plMoveJoyCk();
    virtual void plEquip_Shingen();
    virtual int plRyuhaOkCk(u8);
    virtual int set_lAttack(EMPL_ACTION *, int step);
    virtual int set_RyuhaAttack(EMPL_ACTION *, u32 no);
    virtual int set_lJumpAttack(EMPL_ACTION *);
    virtual int set_hJumpAttack(EMPL_ACTION *);
    virtual int set_Move(EMPL_ACTION *act);
    virtual int set_Guard(EMPL_ACTION *act);
    virtual int set_Wait(EMPL_ACTION *act);
    virtual int set_Ukagai(EMPL_ACTION *);
    virtual int set_Kaihi_L(EMPL_ACTION *);
    virtual int set_Kaihi_R(EMPL_ACTION *);
    virtual int set_Kaihi_M(EMPL_ACTION *);
    virtual int set_Kaihi_B(EMPL_ACTION *);
    virtual int set_Rnd_Ck(EMPL_ACTION *act);
    virtual int set_Ang_Ck(EMPL_ACTION *act);
    virtual int set_Dist_Ck(EMPL_ACTION *act);
    virtual int set_Next_tbl(EMPL_ACTION *act);
    virtual int set_Hp_Ck(EMPL_ACTION *act);
    virtual int set_AtkHit_Ck(EMPL_ACTION *act);
    virtual int set_IF(EMPL_ACTION *act);
    virtual int set_Tame(EMPL_ACTION *act);
    virtual void eplSubMove();

    u32 plStatus;                        /* 0x7B0: PL_STATUS */
    u32 plStatusOld;                     /* 0x7B4 */
    u32 plFlag;                          /* 0x7B8 */
    u32 dmStatus;                        /* 0x7BC */
    u32 dmStatusOld;                     /* 0x7C0 */
    u32 spStatFlag;                      /* 0x7C4 */
    u32 equipFlag;                       /* 0x7C8 */
    u32 ckPlFlagBits;                    /* 0x7CC */
    u32 plBankNo;                        /* 0x7D0 */
    u32 ryuhaBankNo[RYUHA_USE_MAX];      /* 0x7D4: the sound banks of the two special attacks */
    u32 wepBankNo;                       /* 0x7DC */
    u16 footKind;                        /* 0x7E0: the set of footstep and fall sounds: 0, 1 or 2 */
    u32 plCoreBankNo;                    /* 0x7E4 */
    u32 plplComBankNo;                   /* 0x7E8 */
    u32 plemComBankNo;                   /* 0x7EC */
    u32 plEmBankNo;                      /* 0x7F0 */
    PL_CAMERA_FILE *plCamera;            /* 0x7F4 */
    s16 timer;                           /* 0x7F8: for the states of r0_move() */
    s16 timer2;                          /* 0x7FA */
    s16 timer3;                          /* 0x7FC: in the damage states: frames until a repeated hit can hit again */
    s16 timer4;                          /* 0x7FE: mostly frames until a sound is repeated */
    _PLAYER_SKILL plSkillWork;           /* 0x800 */
    _PLAYER_SKILL *plSkill;              /* 0xC48 */
    ATK_PARAM *atkParamTbl;              /* 0xC4C */
    s16 *atkParamNoTbl;                  /* 0xC50 */
    u8 tokusyu_flag;                     /* 0xC54 */
    s8 atkUpLevel;                       /* 0xC55: strength of the bonus of PLFLG_ATK_UP */
    s8 armorNum;                         /* 0xC56: number of remaining pieces of armour of cPlWep1005 or 1107 */
    u8 wepKind;                          /* 0xC57 */
    u8 wepLevel;                         /* 0xC58 */
    VEC airMove;                         /* 0xC60: movement per frame in the air, in its own coordinates */
    VEC pushMove;                        /* 0xC70: push of a hit in this frame */
    s8 leftX;                            /* 0xC80: the sticks of the controller */
    s8 leftY;                            /* 0xC81 */
    s8 rightX;                           /* 0xC82 */
    s8 rightY;                           /* 0xC83 */
    cPlWep *plWep[WEP_MAX];              /* 0xC84: the weapons, defaultWepNum entries */
    u8 ryuhaNo[RYUHA_USE_MAX];           /* 0xCAC: the two equipped special attacks, RYUHA_NONE = none */
    s8 ryuhaSel;                         /* 0xCAE: index of the selected one */
    u8 ryuhaNum;                         /* 0xCAF */
    s8 useryuhaIdx;                      /* 0xCB0 */
    s16 ryuhaTime;                       /* 0xCB2: frames until it can use a special attack again */
    s8 preRyuhaIdx;                      /* 0xCB4 */
    u8 plLevel;                          /* 0xCB5 */
    u8 plAttr;                           /* 0xCB6 */
    u8 plPowerType;                      /* 0xCB7 */
    int exp;                             /* 0xCB8 */
    int defaultWepNum;                   /* 0xCBC */
    int jntNo[CPL_JNT_TBL_MAX];          /* 0xCC0: CPL_JNT_TBL: the joint number of the hand, the foot... */
    int nowAttackType;                   /* 0xCF4 */
    u32 padTrg;                          /* 0xCF8 */
    u32 padOn;                           /* 0xCFC */
    u32 padOnAll;                        /* 0xD00: all bits of padOn since plPadInputClear() */
    u16 padBit;                          /* 0xD04 */
    u16 padBitOld;                       /* 0xD06 */
    u16 padBitTrg;                       /* 0xD08 */
    u16 padBitRel;                       /* 0xD0A */
    int attackStep;                      /* 0xD0C */
    int attackStepOld;                   /* 0xD10: attackStep in the previous frame */
    int preAttackType;                   /* 0xD14 */
    int attackKind[CPL_ATK_TYPE_MAX][ATTACK_STEP_MAX]; /* 0xD18: ATK_CK_WORK::ATK_KIND of each step */
    u32 attackFlag[CPL_ATK_TYPE_MAX][ATTACK_STEP_MAX]; /* 0xF98: ATK_CK_WORK::ATK_FLAG of each step */
    HIT_SE ryuhaHitSe[RYUHA_MAX][ATTACK_STEP_MAX]; /* 0x1218: the hit sound of each step */
    int l2AttackHitSe[10];               /* 0x1498: the hit sounds of the second attack */
    DAMAGE_WORK dmLast;                  /* 0x14C0: the last hit that did damage */
    u8 field_0x1520[0x4];                /* 0x1520: not used */
    u32 comboCounter;                    /* 0x1524 */
    u32 preComboCounter;                 /* 0x1528 */
    int comboTimer;                      /* 0x152C */
    int addComboNum;                     /* 0x1530 */
    int addSPComboNum;                   /* 0x1534 */
    u32 emDieCounter;                    /* 0x1538: number of enemies that the player has defeated */
    u32 preEmDieCounter;                 /* 0x153C: emDieCounter in the previous frame */
    int addEmDieCounter;                 /* 0x1540 */
    int nowGetItemNum;                   /* 0x1544 */
    int preGetItemNum;                   /* 0x1548 */
    int addGetItemNum;                   /* 0x154C */
    int nowGetItemRareNum;               /* 0x1550 */
    int preGetItemRareNum;               /* 0x1554 */
    int addGetItemRareNum;               /* 0x1558 */
    int addSuperComboGaugeNum;           /* 0x155C */
    int addItemGauge;                    /* 0x1560 */
    int superComboGauge;                 /* 0x1564 */
    int oldSuperComboGauge;              /* 0x1568 */
    int maxSuperComboGauge;              /* 0x156C */
    int maxSuperComboGaugeStock;         /* 0x1570 */
    int superComboGaugeStock;            /* 0x1574 */
    int preSuperComboGaugeStock;         /* 0x1578 */
    f32 gamanDamage;                     /* 0x157C */
    int gamanTime;                       /* 0x1580 */
    int invincibleTime;                  /* 0x1584 */
    VEC attackHitEmData;                 /* 0x1590 */
    f32 airSpeed;                        /* 0x15A0: speed of the movement by the stick in the air */
    f32 atari_r;                         /* 0x15A4 */
    f32 kabe_r;                          /* 0x15A8 */
    f32 atkBasePower;                    /* 0x15AC */
    f32 atkWepPower;                     /* 0x15B0 */
    f32 defBasePower;                    /* 0x15B4 */
    f32 defEquipPower;                   /* 0x15B8 */
    f32 gamanMax;                        /* 0x15BC: damage that it withstands before it flinches */
    u32 paramSkillFlg;                   /* 0x15C0 */
    int paramSkillTime;                  /* 0x15C4: frame counter; when it is negative, the next three are reset to 1 */
    f32 runSpeedRate;                    /* 0x15C8 */
    f32 atkBasePowerRate;                /* 0x15CC */
    f32 defBasePowerRate;                /* 0x15D0 */
    f32 camParam[5];                     /* 0x15D4: setCamParam(); never read */
    int zanzouKindSub;                   /* 0x15E8 */
    int zanzouKind;                      /* 0x15EC */
    u8 kakkuOk;                          /* 0x15F0: 1 = can glide */
    u8 kakkuNum;                         /* 0x15F1: remaining glides in this jump */
    u16 plKind;                          /* 0x15F2 */
    VEC tokusyuMove;                     /* 0x1600: movement while tokusyu_flag is set */
    VEC tokusyuTurn;                     /* 0x1610: rotation while tokusyu_flag is set */
    int tobiNo;                          /* 0x1620: the projectile that it has thrown (cTobiCtrl), TOBI_NONE = none */
    s8 wepAttr;                          /* 0x1624 */
    s8 nowDamage;                        /* 0x1625 */
    s16 umaAtkTime;                      /* 0x1626: remaining frames of the horse's attack */
    u16 field_0x1628;                    /* 0x1628: only set to 0, while it is not on a horse */
    s16 expAddTime;                      /* 0x162A: remaining frames of PLFLG_EXP_ADD */
    f32 stickAngle;                      /* 0x162C: direction of the stick in the previous frame, relative to the camera */
    f32 spStatDm;                        /* 0x1630: this and the following members are the values of the SP_STAT_... changes */
    f32 spStatDef;                       /* 0x1634 */
    f32 spStatAtk;                       /* 0x1638 */
    f32 spStatSpeed;                     /* 0x163C */
    int spStatHpSub;                     /* 0x1640 */
    int spStatGaugeSub;                  /* 0x1644 */
    void *evtMotion;                     /* 0x1648 */
    void *evtSequence;                   /* 0x164C */
    int plEventFileCode;                 /* 0x1650 */
    u8 evtMotNo[EVT_MOT_MAX];            /* 0x1654: the motions of an event, played one after the other */
    u8 evtMotLoopNum[EVT_MOT_MAX];       /* 0x165C: number of repetitions of each motion */
    u8 evtMotNum;                        /* 0x1664 */
    u8 field_0x1665[0x3];                /* 0x1665: not used */
    u8 gamanOn;                          /* 0x1668 */
    s8 darkWepDown;                      /* 0x1669: 1 = this attack has already cost it health (ck_DarkWepHpDown) */
    s16 moribundSeTime;                  /* 0x166A: frames until the low health sound is repeated */
    s16 devilTime;                       /* 0x166C: remaining frames of PLFLG_DEVIL */
    u16 blurTime;                        /* 0x166E */
    u8 blurStep;                         /* 0x1670 */
    u8 blurPower;                        /* 0x1671 */
    int emplActTimer;                    /* 0x1674 */
    u16 emplActTblNo;                    /* 0x1678 */
    u8 emplActStep;                      /* 0x167A */
    u8 kaihiDir;                         /* 0x167B */
    u16 noKaihi;                         /* 0x167C: 1 = the AI never dodges */
    u16 field_0x167e;                    /* 0x167E: only set, to the first number in the file of its lists: 60 in most
                                            of them (kaihiTime is the second one) */
    s16 kaihiTimer;                      /* 0x1680: frames until it can dodge again */
    u16 kaihiTime;                       /* 0x1682: initial value of the timer */
    s16 emplActWait;                     /* 0x1684: frames in which the AI does nothing */
    s8 atkTblNo;                         /* 0x1686: index of the current attack list */
    s8 emplKind;                         /* 0x1687: PL_EMPL_KIND */
    u16 atkHitBit;                       /* 0x1688: PL_ATKHIT */
    u16 atkHitBitOld;                    /* 0x168A: atkHitBit of the previous action */
    EMPL_ACTION **atkTbl[2];             /* 0x168C: the action lists of the AI */
    EMPL_ACTION **atkTbl2[2];            /* 0x1694: further lists for EMPL_ACT_NEXT */
    EMPL_ACTION **kaihiTbl[2];           /* 0x169C: reactions to an attack */
    EMPL_ACTION **flyKaihiTbl[2];        /* 0x16A4: reactions while it is knocked away */
    EMPL_ACTION *nowAct;                 /* 0x16AC */
    int eqAddExp;                        /* 0x16B0 */
    f32 equipSpeedRate;                  /* 0x16B4 */
    f32 superComboGaugeRate;             /* 0x16B8 */
    int equipHpAdd;                      /* 0x16BC: health gained per frame */
    int equipHpSub;                      /* 0x16C0: health lost per frame */
    int comboTimeAdd;                    /* 0x16C4: additional frames before a combo ends */
    f32 atkRate;                         /* 0x16C8 */
    f32 defRate;                         /* 0x16CC */
    f32 dmRate;                          /* 0x16D0 */
    int itemHpMax;                       /* 0x16D4: increase of the maximum health by items */
    int itemHpRate;                      /* 0x16D8 */
    f32 atkEquipPower;                   /* 0x16DC */
    f32 defEquipPower2;                  /* 0x16E0 */
    u8 criticalAdd;                      /* 0x16E4: additional chance of a critical hit, in percent */
    u8 hajikiTimeSub;                    /* 0x16E5: reduction of the time in which a guard deflects an attack, in frames; nothing sets it */
    s8 resurrectNum;                     /* 0x16E6: number of remaining revivals */
    /* size 0x16F0 */
};

/* Positive, even for a motion that is played backwards. */
static inline f32 getPlMotionSpeed(cPl *pl)
{
    f32 speed = pl->motion.motion[MOTION_HALF_0].speed;
    if (pl->motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE)
        speed = -speed;
    return speed;
}

static inline void setPlMotionSpeed(cPl *pl, f32 speed)
{
    if (pl->motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE)
        speed = -speed;
    pl->motion.motion[MOTION_HALF_0].speed = speed;
}

#endif
