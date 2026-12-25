#ifndef CENEMY_H
#define CENEMY_H

#ifndef COBJ_H_NAME
#define COBJ_H_NAME "D:/muhon/prog/cobj.h"
#endif
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cMotion2.h"
#include "Damage.h"
#include "cCloth.h"
#include "vec.h"

class cYarare;
class cEnemyHuman;

enum eEmId
{
    /* The soldiers: EM_ID_ZAKO_NUM for each army; the first of them are in the order of EM_TYPE */
    EM_ID_ZAKO_TOP = 0x16,
    EM_ID_ZAKO_NUM = 42,
    /* The horses */
    EM_ID_UMA00 = 0x255,
    EM_ID_UMA01,
    EM_ID_PL_TOP = 0x257, /* the 22 characters that are also playable */
    EM_ID_PL_NUM = 22,
    EM_ID_PL_LAST = EM_ID_PL_TOP + EM_ID_PL_NUM - 1,
    /* the first weapon of each character */
    EM_ID_WEP_PL00 = 0x26D,
    EM_ID_WEP_PL01 = 0x278,
    EM_ID_WEP_PL01_SAYA = 0x27D, /* the sheaths, four for each weapon; the weapon 4 has the first two of the weapon 0, those of 5 begin at + 19.
                                    Weapons 2 and 5 have only a clasp that holds the bare swords */
    EM_ID_WEP_PL02 = 0x294,
    EM_ID_WEP_PL02_ARM = 0x29A, /* guards for the arms, a pair for each of the weapons 3 to 5 */
    EM_ID_WEP_PL03 = 0x2A0,
    EM_ID_WEP_PL03_CHAOS = 0x2A7, /* cPlWep0307 */
    EM_ID_WEP_PL03_10 = 0x2AA,
    EM_ID_WEP_PL03_11,
    EM_ID_WEP_PL03_12,
    EM_ID_WEP_PL04 = 0x2AD,
    EM_ID_WEP_PL04_GATLING = 0x2B2,  /* cPlWep0405 */
    EM_ID_WEP_PL04_LONG_GUN = 0x2B3, /* cPlWep0406 */
    EM_ID_WEP_PL05 = 0x2B8,
    EM_ID_WEP_PL06 = 0x2C3,
    EM_ID_WEP_PL06_SAYA = 0x2C4, /* the empty sheath */
    EM_ID_WEP_PL07 = 0x2D0,
    EM_ID_WEP_PL07_ARROW = 0x2D7,
    EM_ID_WEP_PL08 = 0x2DB,
    EM_ID_WEP_PL09 = 0x2E6,
    EM_ID_WEP_PL09_BUNSHIN = 0x2F0, /* cPlWep0905: a double of cPl09 */
    EM_ID_WEP_PL09_07 = 0x2F2,      /* cPlWep0907 */
    EM_ID_WEP_PL10 = 0x2F5,
    EM_ID_WEP_PL10_ARMOR = 0x2FA, /* cPlWep1005: a skull; five of them are his armour */
    EM_ID_WEP_PL11 = 0x300,
    EM_ID_WEP_PL11_ARMOR = 0x307, /* cPlWep1107: a small angel; five of them are his armour */
    EM_ID_WEP_PL11_RYUHA1 = 0x308,
    EM_ID_WEP_PL11_SP = 0x309,
    EM_ID_WEP_PL12 = 0x30B,
    EM_ID_WEP_PL12_JAR = 0x311, /* a jar that cPl12 sometimes holds in the other hand */
    EM_ID_WEP_PL13 = 0x316,
    EM_ID_WEP_PL13_MODE = 0x31B,   /* a pack with two nozzles; it, the shield and the wheel (SP) also use cPlWep1300 */
    EM_ID_WEP_PL13_SHIELD = 0x31D,
    EM_ID_WEP_PL13_SP = 0x31E,
    EM_ID_WEP_PL14 = 0x321,
    EM_ID_WEP_PL14_SAYA = 0x322, /* the empty sheath */
    EM_ID_WEP_PL15 = 0x32E,
    EM_ID_WEP_PL15_KAGE = 0x338,  /* cPlWep1505: a double of cPl15 */
    EM_ID_WEP_PL15_ARMOR = 0x339, /* cPlWep1500: a throwing star with five points; four of them are her armour */
    EM_ID_WEP_PL15_07 = 0x33A,    /* cPlWep1507 */
    EM_ID_WEP_PL16 = 0x33D,
    EM_ID_WEP_PL16_SHOULDER = 0x33E, /* a plate for the shoulder */
    EM_ID_WEP_PL17 = 0x348,
    EM_ID_WEP_PL18 = 0x355,
    EM_ID_WEP_PL19 = 0x360,
    EM_ID_WEP_PL20 = 0x36B,
    /* The weapons of the enemies; cEmCtrl::EnemyInit() assigns them:
       000 sword, 001 spear, 002 bow, 003 rock (EM_TYPE_IWA), 004 straight sword of a ninja, 005 gun, 006 horn (a conch),
       007 the load on the back of EM_TYPE_NIGE, 009 studded club of EM_TYPE_TOSSHIN, 010 bomb, 011 shield,
       012 wooden log of EM_TYPE_FIRE (EM_ID_KAWARIMI has the same model), 013 kite of a ninja,
       015 iron hammer of EM_TYPE_HAMMER, 016 broad curved sword of EM_TYPE_BUSYOU_5, 056 and 057 sword and spear of a general.
       cEmCtrl::get_WepeID() replaces them with the special weapons of an army:
       008 and 014 ARMY_ITSUKI: a hoe as the sword, a spade as the spear
       017 to 024 ARMY_ODA: sword, spear, bow, sword and spear of a general, blade of a ninja, club, hammer (a huge axe)
       025 to 035 ARMY_HOUJO: the same eight, then horn, shield, wings as the kite
       036 to 046 ARMY_AKECHI: the same eleven; sickles as the sword of a general and the blade of a ninja, the wings of a bat
       047 to 055 ARMY_MAEDA: axe as the sword, spear, bow, sword and spear of a general, hammer, horn, shield, banner
       058 to 065 sword and spear of the generals of the others, in pairs: 058 ARMY_UESUGI and ARMY_MOURI,
       060 ARMY_TAKEDA, ARMY_TOKUGAWA, ARMY_IMAGAWA and ARMY_ITSUKI, 062 ARMY_DATE and ARMY_SHIMADSU, 064 ARMY_XAVIER. */
    EM_ID_WEP000 = 0x378,
    EM_ID_WEP001,
    EM_ID_WEP002,
    EM_ID_WEP003,
    EM_ID_WEP004,
    EM_ID_WEP005,
    EM_ID_WEP006,
    EM_ID_WEP007,
    EM_ID_WEP008,
    EM_ID_WEP009,
    EM_ID_WEP010,
    EM_ID_WEP011,
    EM_ID_WEP012,
    EM_ID_WEP013,
    EM_ID_WEP014,
    EM_ID_WEP015,
    EM_ID_WEP016,
    EM_ID_WEP017,
    EM_ID_WEP018,
    EM_ID_WEP019,
    EM_ID_WEP020,
    EM_ID_WEP021,
    EM_ID_WEP022,
    EM_ID_WEP023,
    EM_ID_WEP024,
    EM_ID_WEP025,
    EM_ID_WEP026,
    EM_ID_WEP027,
    EM_ID_WEP028,
    EM_ID_WEP029,
    EM_ID_WEP030,
    EM_ID_WEP031,
    EM_ID_WEP032,
    EM_ID_WEP033,
    EM_ID_WEP034,
    EM_ID_WEP035,
    EM_ID_WEP036,
    EM_ID_WEP037,
    EM_ID_WEP038,
    EM_ID_WEP039,
    EM_ID_WEP040,
    EM_ID_WEP041,
    EM_ID_WEP042,
    EM_ID_WEP043,
    EM_ID_WEP044,
    EM_ID_WEP045,
    EM_ID_WEP046,
    EM_ID_WEP047,
    EM_ID_WEP048,
    EM_ID_WEP049,
    EM_ID_WEP050,
    EM_ID_WEP051,
    EM_ID_WEP052,
    EM_ID_WEP053,
    EM_ID_WEP054,
    EM_ID_WEP055,
    EM_ID_WEP056,
    EM_ID_WEP057,
    EM_ID_WEP058,
    EM_ID_WEP059,
    EM_ID_WEP060,
    EM_ID_WEP061,
    EM_ID_WEP062,
    EM_ID_WEP063,
    EM_ID_WEP064,
    EM_ID_WEP065,
    EM_ID_TAMA_TOP = 0x3BA,    /* projectiles and similar objects: cTobiBase::Init() defines how they move */
    EM_ID_TAMA_PL11 = 0x3C0,
    EM_ID_TAMA_PL11_RYUHA2 = 0x3C1,
    EM_ID_TAMA_PL11_SP = 0x3CF,
    EM_ID_EVENT_ARROW = 0x3BA, /* the arrow above the location of an event */
    EM_ID_TAMA_YUMI = 0x3BA,
    EM_ID_TAMA_TEPPOU,
    EM_ID_TAMA_IWA,
    EM_ID_TAMA_PL07_BIGARROW,
    EM_ID_TAMA_PL08_SNOWMAN,
    EM_ID_TAMA_PL14_HAWK,
    EM_ID_TAMA_TAIHO,
    EM_ID_TAMA_XAVI,
    EM_ID_TAMA_PL00,           /* the projectile of cPl00: an eagle */
    EM_ID_TAMA_PL07_ARROW,
    EM_ID_TAMA_SENKO,
    EM_ID_TAMA_PL07_LIGHTNING,
    EM_ID_TAMA_ARROWRAIN,
    EM_ID_TAMA_PL07_RYUHA4,
    EM_ID_TAMA_PL07_ARROW_CHARGE,
    EM_ID_TAMA_PL07_RYUHA1,
    EM_ID_KAWARIMI,            /* the wooden log that a ninja leaves in his place */
    EM_ID_TAMA_DENJIN,
    EM_ID_FLY_SHOT,            /* a bomb: of a ninja in the air, of a cEm24 or of the roulette */
    EM_ID_TAMA_19,
    EM_ID_TAMA_PL07_L_ATTACK,  /* starts from the weapon */
    EM_ID_TAMA_TAIKI,          /* an attack that stays in one place */
    EM_ID_TAMA_YUMI_FIRE,
    EM_ID_TAMA_PL08_SNOWBALL,
    EM_ID_TAMA_SENKO_2,
    EM_ID_TAMA_HADOUKEN,
    EM_ID_TAMA_OFFENCE,
    EM_ID_TAMA_PL08_JSB,
    EM_ID_TAMA_PL14_HAWK_2,
    EM_ID_TAMA_SENBON,
    EM_ID_TAMA_STRAIGHT,
    EM_ID_TAMA_PL01_L2ATK,
    EM_ID_TAMA_TAIKI_2,
    EM_ID_TAMA_EM24_ARROW,
    EM_ID_TAMA_END = 0x3DC,
    EM_ID_NONE = 0x3DE,        /* no weapon */
    EM_ID_MAX = 0x7fffffff
};

/* cEnemy::emflg */
enum EM_FLAG
{
    EMFLG_PL = 0x3,                /* the player (one bit for each of the next two) */
    EMFLG_PL_SELF = 0x1,           /* the player himself */
    EMFLG_PL_WEP = 0x2,            /* the player's weapons and horse */
    EMFLG_FRIEND = 0x4,            /* on the player's side, including the player */
    EMFLG_ENEMY = 0x8,
    EMFLG_10 = 0x10,               /* treated as an enemy by cTobiCtrl; nothing sets it */
    EMFLG_HAJIKI = 0x40,           /* only for setHajiki(), which nothing calls */
    EMFLG_NO_HIT = 0x80,           /* cannot be hit: hidden, waiting for an event, or a horse without a rider */
    EMFLG_DIE_EVENT = 0x100,       /* its health is 0 (setEmDie) */
    EMFLG_KAGE = 0x1000,           /* has a shadow */
    EMFLG_DIE = 0x2000,            /* its death or its escape is over: it fades out and is removed */
    EMFLG_NO_TARGET = 0x4000,      /* an object or a horse: never a target */
    EMFLG_MOVED = 0x8000,          /* already moved in this frame by cEmCtrl::EmMoveCore() */
    EMFLG_ALWAYS_MOVE = 0x10000,   /* updated even if the camera does not see it (cEmCtrl::em_clip_ck) */
    EMFLG_OBJECT = 0x20000,        /* an object, not a soldier (cEm25) */
    EMFLG_EMPL = 0x40000,          /* a playable character controlled by the AI */
    EMFLG_EMPL_WEP = 0x80000,      /* the weapons of such a character */
    EMFLG_UMA = 0x100000,          /* a horse (cEm35) */
    EMFLG_DROP_ITEM = 0x200000,    /* drops an item when it dies */
    EMFLG_NO_PIYO = 0x400000,      /* cannot be stunned */
    EMFLG_EVENT_WAIT = 0x1000000,  /* its event has not happened yet */
    EMFLG_NO_GAUGE = 0x2000000,    /* has no normal health bar: none at all (cEm25, cEm35), or a special one (cEm24) */
    EMFLG_CAMERA_ALPHA_OUT = 0x4000000 /* fades out in front of the camera */
};

enum
{
    HP_ALL = 0x7FFFFFFF /* lifeDownSet(): damage that nobody survives */
};

/* cEnemy::emType */
enum EM_TYPE
{
    EM_TYPE_SWORD = 0,       /* a soldier with a sword, */
    EM_TYPE_SPEAR = 1,       /* a soldier with a spear; also a cEm16 that has lost its shield */
    EM_TYPE_YUMI = 2,        /* an archer */
    EM_TYPE_YUMI_RENSYA = 3, /* an archer who shoots several arrows in a row */
    EM_TYPE_TEPPOU = 4,      /* a soldier with a gun */
    EM_TYPE_BUSYOU_5 = 5,    /* a general with a broad sword of his own (EM_ID_WEP016): cEmBase::busyouCk() treats him as one;
                                he appears in battles only as a named leader of a unit */
    EM_TYPE_SHINOBI = 6,     /* a ninja */
    EM_TYPE_SHINOBI_2 = 7,   /* a ninja who can vanish and leave a wooden log in his place (cEm06::check_Kawarimi) */
    EM_TYPE_BUSYOU = 8,      /* generals: 8 to 15; even types have a sword, odd types a spear */
    EM_TYPE_BUSYOU_9 = 9,
    EM_TYPE_BUSYOU_10 = 10,
    EM_TYPE_BUSYOU_11 = 11,
    EM_TYPE_BUSYOU_12 = 12,
    EM_TYPE_BUSYOU_13 = 13,
    EM_TYPE_BUSYOU_14 = 14,
    EM_TYPE_BUSYOU_15 = 15,
    EM_TYPE_SHIELD = 16,     /* a soldier with a shield (cEm16) */
    EM_TYPE_HORN = 17,       /* a soldier who calls others with a horn, or a messenger (cEm17) */
    EM_TYPE_IWA = 18,        /* four large soldiers (cEm20): one who throws rocks, */
    EM_TYPE_HAMMER = 19,     /* with a hammer, */
    EM_TYPE_TOSSHIN = 20,    /* one who charges at his target, */
    EM_TYPE_FIRE = 21,       /* and one whose weapon throws fire */
    EM_TYPE_BOMB = 22,       /* runs at his target with a bomb or with poison (cEm17) */
    EM_TYPE_NIGE = 23,       /* a fleeing soldier (cEm17) */
    EM_TYPE_MACHINE = 24,    /* the war machine on four legs (cEm24) */
    EM_TYPE_OBJECT = 25,     /* a breakable object (cEm25) */
    EM_TYPE_KIBA = 26,       /* a soldier on a horse (cEm26) */
    EM_TYPE_DEMOLITION = 27, /* only in the tables of the armies: the demolition man of r002 and three allies there, an EM_TYPE_BOMB, */
    EM_TYPE_DENREI = 28,     /* and the three messengers of r000, an EM_TYPE_HORN */
    EM_TYPE_UMA = 35,        /* the horses */
    EM_TYPE_EMPL = 36,       /* playable characters controlled by the AI, and their weapons */
    EM_TYPE_PL = 42          /* the player and the player's weapons */
};

/* cEnemy::workType: how its memory is reused after its death */
enum WORK_TYPE
{
    WORK_TYPE_NONE = -1,
    WORK_TYPE_ZAKO = 0, /* kept in cEmGroupInfo::stock for the next soldier */
    WORK_TYPE_WEP = 2   /* the same for a weapon, in cEmGroupInfo::stockWep */
};

/* cEnemy::attrEff: the ATK_CK_WORK::ATK_ATTR of the current effect of an element (fire, ice...), ATK_ATTR_NONE = none */

class cObjMove : public cObj
{
public:
    virtual ~cObjMove() {}
    virtual void PartsWorldCalc()
    {
        motion.blendMotion();
        PartsWorldCalcCore();
    }
    virtual void CalcWorldLight() { cObj::CalcWorldLight(); }

    cMotion2 motion;  /* 0x340 */
    VEC oldPos;       /* 0x520: position in the previous frame */
    VEC oldAng;       /* 0x530: rotation in the previous frame */
    /* size 0x540 or more */
};

/* The base class of everything that can be hit or can attack: enemies, allies, players, their weapons and projectiles. */
class cEnemy : public cObjMove
{
public:
    enum
    {
        CK_ID = 0xFFF1 /* ckId of every constructed object */
    };

    virtual void CalcWorldLight();
    void lifeDownSet(int down);
    /* Returns whether it was hit; returns true only once for each hit. */
    int isDamaged();
    void setDmCnt(s16 cnt);
    void moveDmCnt();
    cEnemyHuman *getAtkHitEmPtr(int no);
    void setAtkHitEmPtr(int no, cEnemy *em);
    /* Adds a sphere at a joint where attacks can hit it. */
    void createYarareAtWork(u16 partsNo, u16 flag, f32 radius, f32 x, f32 y, f32 z);
    void freeYarareAtWork();
    void ckBlockNoTblMake();
    int seqCallfreeChk(u32, u32);
    /* Applies the effect of the hit in dm: ATK_PARAM, or the default for its kind. */
    void setDamageParamDmCnt();
    void setDamageParamFlyParam();
    void setDamageParamBlockTime();
    void setDamageParamZmove();
    void setDamageParamAngY();
    void motStopMotMove();
    void conboGaugeSet(int, u32);
    /* Adds num to the combo of the player; at 100, 200 ... hits an item appears. */
    void conboCountSet(int damage, u32 num);
    /* Calculates the damage of the hit in dm. */
    int dmCalc(u32 defence);
    void loadClothData(u32 fileNo);
    void releaseClothData();
    void stopCloth(u32 no);
    /* Finds the joint closest to from that can be hit; 0 = there is at most one. */
    int get_HitYarare(f32 *from, u16 &partsNo);
    virtual void setId(eEmId id_) { id = id_; }
    virtual int getId() const { return id; }
    u32 *getEmflg() { return &emflg; }
    u32 *getEmflgOld() { return &emflgOld; }
    void setHajiki() { emflg |= EMFLG_HAJIKI; }
    void setScale(f32 scale_) { scale = scale_; }
    f32 getScale() { return scale; }
    int check_EmPl()
    {
        if ((*getEmflg() & EMFLG_EMPL) || (*getEmflg() & EMFLG_EMPL_WEP))
            return 1;
        return 0;
    }
    cEnemy()
    {
        workId = 0;
        yarareNum = 0;
        workType = WORK_TYPE_NONE;
        ckId = CK_ID;
    }
    virtual ~cEnemy() {}
    virtual void evtReturn() {}
    virtual void evtStart() {}
    virtual void moveBasaraUpTimer();
    void setWorkType(s8 workType_) { workType = workType_; }
    s8 getWorkType() { return workType; }
    void setAtkHitEmNum(int atkHitEmNum_) { atkHitEmNum = atkHitEmNum_; }
    int getHp() const { return hp; }
    int getOldHp() const { return oldHp; }
    int getInitHp() const { return initHp; }
    void setHp(int a)
    {
        oldHp = a;
        hp = a;
        initHp = a;
    }
    void setHpNoInit(int hpNoInit) { hp = hpNoInit; }
    void setEmType(u8 emType_) { emType = emType_; }
    u8 getEmType() { return emType; }
    void SetEmCameraAlphaFadeOutFlg() { emflg |= EMFLG_CAMERA_ALPHA_OUT; }
    void ResetEmCameraAlphaFadeOutFlg() { emflg &= ~EMFLG_CAMERA_ALPHA_OUT; }
    int IsCameraAlphaFadeOut() { return emflg & EMFLG_CAMERA_ALPHA_OUT; }
    void setEmDie() { emflg |= EMFLG_DIE_EVENT; }
    int isEmDie() { return emflg & EMFLG_DIE_EVENT; }
    s16 getBlockNo() const { return blockNo; }
    s16 getBlockNoOld() const { return blockNoOld; }
    void setBlockNo(int a)
    {
        blockNoOld = blockNo;
        blockNo = a;
    }
    void ckBlockNoTblInit() {}
    u16 getWorkId() const { return workId; }
    void setWorkId(u32 workId_) { workId = workId_; }
    f32 getKageY() const { return kageY; }
    void setKageY(f32 kageY_) { kageY = kageY_; }
    s16 getDmCnt() { return dmCnt; }
    virtual void r0_init() {}
    virtual void r0_move() {}
    virtual void Dm_ck() {}
    virtual void motStopTimerMove();
    u32 *getDefMotFlg() { return &defMotFlg; }
    u16 get_motStopTimer() { return motStopTimer; }
    void set_motStopTimer(u16 motStopTimer_) { motStopTimer = motStopTimer_; }
    f32 *getWorldPos() { return getWMat2()[3]; }
    f32 *getOldWorldPos() { return get_oldWMat()[3]; }
    f32 *getWorldAng()
    {
        if (parentFlag & PARENT_ATTACHED)
            return parentObj->ang;
        return ang;
    }
    u16 getBasaraUpTime() { return basaraUpTime; }
    void settBasaraUpTime(s16 tBasaraUpTime) { basaraUpTime = tBasaraUpTime; }
    u8 getClothNum() { return clothNum; }
    void setClothNum(u8 clothNum_) { clothNum = clothNum_; }
    CLOTH_INFO *getClothInfoTbl() { return clothInfoTbl; }
    void setClothInfoTbl(CLOTH_INFO *clothInfoTbl_) { clothInfoTbl = clothInfoTbl_; }
    CLOTH_FILE *getClothDataPtr() { return clothDataPtr; }
    void setClothDataPtr(u32 *clothDataPtr_) { clothDataPtr = (CLOTH_FILE *)clothDataPtr_; }
    s8 getYarareNum() { return yarareNum; }
    u16 getCkId() { return ckId; }
    s8 getAtkHitEmNum() { return atkHitEmNum; }
    void setRno01(u8 rno0_, u8 rno1_)
    {
        rno0 = rno0_;
        rno1 = rno1_;
        rno2 = 0;
        rno3 = 0;
    }
    void setRno0123(u8 rno0_, u8 rno1_, u8 rno2_, u8 rno3_)
    {
        rno0 = rno0_;
        rno1 = rno1_;
        rno2 = rno2_;
        rno3 = rno3_;
    }
    void setRno12(u8 rno1_, u8)
    {
        rno1 = rno1_;
        rno2 = 0;
    }

    cYarare *yarare;          /* 0x540: list of the spheres where it can be hit */
    int mdbNo;                /* 0x544: numbers of its files: FILE_MDB_TOP... */
    int t32No;                /* 0x548 */
    int pkmNo;                /* 0x54C */
    int pksNo;                /* 0x550 */
    u8 rno0;                  /* 0x554: this and the next members are the states of its functions */
    u8 rno1;                  /* 0x555 */
    u8 rno2;                  /* 0x556 */
    u8 rno3;                  /* 0x557 */
    u8 field_0x558[0x8];      /* 0x558: padding */
    DAMAGE_WORK dm;           /* 0x560: the last hit it received */
    u32 defMotFlg;            /* 0x5C0: the default flags of its motions */
    u32 emflg;                /* 0x5C4: EM_FLAG */
    u32 emflgOld;             /* 0x5C8: emflg in the previous frame */
    int hp;                   /* 0x5CC */
    int oldHp;                /* 0x5D0 */
    int initHp;               /* 0x5D4: maximum health */
    f32 oldAngY;              /* 0x5D8: ang[1] at the start of the frame; never read */
    s16 blockNo;              /* 0x5DC */
    s16 blockNoOld;           /* 0x5DE */
    f32 scale;                /* 0x5E0 */
    u8 field_0x5e4[0x1];      /* 0x5E4: not used */
    s8 fireKill;              /* 0x5E5: 1 = the fire effect can kill it */
    s16 basaraUpTime;         /* 0x5E6: frames in which hits on it do more damage and count more for the combo */
    f32 kageY;                /* 0x5E8: height of its shadow */
    s16 battleWait;           /* 0x5EC: frames until it can attack again */
    u8 emType;                /* 0x5EE: EM_TYPE */
    u8 attrEff;               /* 0x5EF: ATK_CK_WORK::ATK_ATTR of the current effect of an element (fire, ice...) */
    s16 dmCnt;                /* 0x5F0: frames in which it cannot be hit */
    u16 motStopTimer;         /* 0x5F2 */
    f32 dmFlySpeedY;          /* 0x5F4 */
    f32 dmFlyAddY;            /* 0x5F8 */
    f32 dmFlySpeedY2;         /* 0x5FC */
    f32 dmFlyAddY2;           /* 0x600 */
    f32 dmZmove;              /* 0x604 */
    f32 dmAngY;               /* 0x608 */
    u8 clothNum;              /* 0x60C */
    s8 yarareNum;             /* 0x60D */
    u16 ckId;                 /* 0x60E: always CK_ID */
    CLOTH_INFO *clothInfoTbl; /* 0x610 */
    CLOTH_FILE *clothDataPtr; /* 0x614 */
    cEnemy *atkHitEm[cDamage::ATK_HIT_MAX];    /* 0x618: the targets hit by its attack */
    s8 atkHitEmNum;           /* 0x638 */
    s8 workType;              /* 0x639: WORK_TYPE */
    u16 workId;               /* 0x63A */
    int id;                   /* 0x63C: eEmId */
    /* size 0x640 or more */
};

/* speed is positive, even for a motion that is played backwards. */
inline void setHalfSpeed(cMotion2 *motion, MOTION_HALF half, f32 speed)
{
    motion->motion[half].speed = (motion->motion[half].flag & _Motion::FLAG_REVERSE) ? -speed : speed;
}

inline void setMotionSpeed(cEnemy *em, f32 speed)
{
    setHalfSpeed(&em->motion, MOTION_HALF_0, speed);
}

#endif
