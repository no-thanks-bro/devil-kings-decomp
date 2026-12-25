#ifndef CEMCTRL_H
#define CEMCTRL_H

#include "cEnemy.h"
#include "cEnemyHuman.h"
#include "cEmGroupInfo.h"
#include "cMemory.h"
#include "cListCtrl.h"
#include "cObj.h"
#include "cYarare.h"
#include "cRoot.h"
#include "Damage.h"
#include "eArmyId.h"
#include "main.h"
#include "types.h"
#include "vec.h"

struct OBA_SUB;
struct SEARCH_TOBI_TARGET_DATA;
struct _PLAYER_PARAM;
class cEm35;
class cEmBase;
class cEmOrigin;
class cEnemyHuman;
class cPl;

/* An enemy in the order of the update (cEmCtrl::emCamSort). */
class EM_MOVEING
{
public:
    cEnemyHuman *em;  /* 0x0 */
    EM_MOVEING *prev; /* 0x4 */
    EM_MOVEING *next; /* 0x8 */
};

/* An upright cylinder: a part of the space that a body occupies (cOba). */
struct OBA_SUB
{
    VEC pos;             /* 0x000: the centre of its base */
    VEC oldPos;          /* 0x010: pos in the previous frame */
    VEC ofs;             /* 0x020: offset from the joint or body */
    MTX *mat;            /* 0x030: the matrices of the joint that it is attached to, NULL = at the position of the body */
    u16 flag;            /* 0x034: cOba::OBA_SUB_OFF ... */
    u16 used;            /* 0x036 */
    f32 radius;          /* 0x038 */
    f32 height;          /* 0x03C */
    OBA_SUB *next;       /* 0x040 */
    u8 field_0x44[0xC];  /* 0x044: padding */
    /* size 0x50 */
};

struct SEARCH_TOBI_TARGET_DATA
{
    f32 range; /* 0x0: range to both sides, as an angle */
    f32 dist;  /* 0x4: maximum distance */
};

/* A model that others are copied from: the soldiers of one kind share one, and so do their weapons. */
class cEmOrigin : public cObj
{
public:
    virtual void Initialize() {}
    virtual void Main() {}
    virtual void Release() {}
    virtual void setId(eEmId a) { id = a; }
    virtual int getId() const { return id; }

    int mdbNo;           /* 0x340: the numbers of its files: FILE_MDB_TOP... */
    int t32No;           /* 0x344 */
    int pkmNo;           /* 0x348 */
    int pksNo;           /* 0x34C */
    int id;              /* 0x350 */
    u8 field_0x354[0xC]; /* 0x354: padding */
    /* size 0x360 or more */
};

/* A part of the scenery that can be hit, such as a door. */
class SET_YARARE
{
public:
    void createYarareAtWork(f32 radius, f32 x, f32 y, f32 z);
    void freeYarareAtWork();
    virtual ~SET_YARARE() {}

    int on;              /* 0x000 */
    int wait;            /* 0x004: set to 30 by a hit (r010); never read */
    int hit;             /* 0x008 */
    int kind;            /* 0x00C: EM_FLAG: the side it belongs to */
    int hp;              /* 0x010 */
    f32 damage;          /* 0x014: power of this attack */
    ATK_CK_WORK atk;     /* 0x018: the last attack that hit it */
    cYarare *yarare;     /* 0x050: the areas in which it can be hit, a list */
    /* 0x054: virtual table */
    /* size 0x58 */
};

/* The file with the strength of the enemies: each kind (cEnemy::emType), and the changes by the difficulty. */
enum
{
    EM_TYPE_NUM = 42
};

struct EM_DIFFICULTY_RATE
{
    enum
    {
        LEVEL_NUM = 9
    };

    f32 hp[LEVEL_NUM];         /* 0x00: by PLAYER_STATUS::battleCounter */
    f32 atkPower[LEVEL_NUM];   /* 0x24 */
    f32 atkFreq[LEVEL_NUM];    /* 0x48 */
    f32 emplHp[LEVEL_NUM];     /* 0x6C: the same for playable characters */
    f32 emplAtkPower[LEVEL_NUM]; /* 0x90 */
};

struct EM_PARAM_FILE
{
    EM_EXT emExt[EM_TYPE_NUM];            /* 0x000 */
    EM_DIFFICULTY_RATE difficultyRate[4]; /* 0x888 */
};

/* A horse of this battle. */
struct UMA_SET
{
    cEmGroupInfo::EM_GROUP_INFO *group; /* 0x00 */
    u32 emId;     /* 0x04: EM_INFO::emId */
    int id;       /* 0x08: eEmId */
    u8 infoNo;    /* 0x0C: its index in the group */
    cEm35 *em;    /* 0x10 */
};

/* Sounds of cEmCtrl::seBankNo that several files play */
enum
{
    SE_BATTLE_SIGN = 0xC9, /* the men of a general are about to attack together; a fever starts (cEmGroupInfo) */
    SE_BATTLE_FEAT = 0xCF  /* 50, 100 ... enemies are defeated; a combo of 100, 200 ... hits; a commander falls (cEmGroupInfo) */
};

/* Everybody who fights in a battle, on both sides, with weapons and projectiles: makes them, moves them, and holds what
   they share. */
class cEmCtrl
{
public:
    enum
    {
        SET_YARARE_MAX = 5,
        EM_PL_MAX = 10,
        UMA_MAX = 7,
        EP_TEX_MAX = 30,
        MOVE_MAX = 59,
        EM_ARRAY_MAX = 100,
        EFM_ARRAY_MAX = 20,
        FIRST_TAMA_MAX = 30,
        FIRST_ZAKO_MAX = 576 /* from EM_ID_ZAKO_TOP to EM_ID_UMA00; EM_ID_UMA01 would be one more and is never checked */
    };
    enum /* emTypeConv: other soldiers instead of the usual ones */
    {
        EM_TYPE_CONV_NONE = 0,
        EM_TYPE_CONV_HARD = 1
    };
    /* A playable character, here as an enemy or an ally. */
    struct EM_PL_WORK
    {
        int id;         /* 0x0: eEmId, -1 = none */
        u32 emId;       /* 0x4: EM_INFO::emId */
        u16 plKind;     /* 0x8: id - EM_ID_PL_TOP */
        u8 wepKind;     /* 0xA */
        u8 wepLevel;    /* 0xB */
    };

    SET_YARARE *crateSetYarare(int hp, u32 kind);
    void getEmPlId(u8, u8 setNo);
    int convEmType(u32 id, u32 conv);
    int getEmSetEmId(s16 nameId, u32 groupId, u32 side, u32 no);
    void EmSetDataLoad(u8, u8 setNo);
    void em_param_load();
    void Em_release();
    void Em_work_relase();
    void Em_initialize();
    void umaRide(u32 emId, u32 umaId);
    void umaOri(u32 emId, u32 umaId);
    void Em_array_init();
    cYarare *getYarareWork();
    void freeYarareWork(cYarare *work);
    OBA_SUB *getObaSub();
    void freeObaSubWork(OBA_SUB *work);
    int getPlIdFromWepId(eEmId id);
    cObj *CreateEm(eEmId id, u8 emPl);
    int getEmWorkType(eEmId id);
    cEmOrigin *CreateEm_ZakoWep(eEmId id, cEmOrigin *em);
    void CopyEm_Zako(eEmId id, cEnemy *em);
    int ckCopyMotoWork(eEmId id);
    int getArmyWeapon(eArmyId army);
    int ckPartsWorkNum(u32 num);
    cEnemy *CreateEmWepE(eEmId id);
    void EmWepWorkDel(cEnemy *em);
    void EmWepWorkFree();
    void EnemyInit(cEmBase *em, u32);
    void emSE_Init(cEmBase *em);
    void emArrayInit();
    void emDrawClipCk(cEnemyHuman *em);
    cEnemyHuman *ckPlUma(cPl *pl, u32 *ok);
    void emCamSort();
    void emClipOutCk(cEnemyHuman *em);
    void EmDrawMaxCtrl();
    void EmMove();
    int EmMoveCore(cEnemyHuman *em);
    void EmMovePreparation();
    int isDrawPositionNowAndOld(cEnemyHuman *em);
    void EmMdlMove();
    cEnemyHuman *EmSearchNear(cEnemyHuman &em, u32 side, f32 &dist);
    f32 EmDist(cEnemy &a, cEnemy &b);
    int getNowEmNum();
    int getEmId(u32 no, u32 side);
    int retLife(u32 no);
    void EmArmyOnlyEmWepLoad(eArmyId army);
    void EmDefaultEmWepLoad();
    void EmDataLoad(u32 id);
    void EmDataSetup(cEnemy *em);
    void EmDataSetup_ZAKO(cEmOrigin *em, int partsNum);
    cEnemyHuman *SearchTobiTarget(cEnemy &em, SEARCH_TOBI_TARGET_DATA &data, u16 &partsNo, u8 all);
    int getBlockNo(f32 *pos);
    int em_clip_ck(cEnemyHuman *em);
    void call_Attack_SE(f32 *pos, eEmId wepId);
    int call_DmCheck_SE(f32 *pos, u32 bankNo, u32 no, u8 often);
    void call_Guard_SE(f32 *pos, u32 bankNo, u32 no);
    void countdown_SE_Count();
    int setWepIdData(u16 *wepId, u32 id, u8 ryuha0, u8 ryuha1, u8 wepKind);
    int setBuffWepId(u16 *wepId, int num, u16 id);
    int checkSameWepId(u16 *wepId, int num, u16 id);
    void setEmMoveBlock();
    void move_FirstCreate_PlTama();
    void set_FirstCreate_PlTama(eEmId id);
    void initFirstCreate_PlTama();
    void endFirstCreate_PlTama();
    void initFirstCreate();
    void endFirstCreate();
    void setFirstCreate(eEmId id);
    void moveFirstCreate();
    int ck_WepeUse(eEmId id, eArmyId mikata, eArmyId teki);
    f32 getFeverDamageRate();
    void emArrayPushBack(cObj *obj);
    cObj **emArrayBegin();
    cObj **emArrayEnd();
    int emArraySize();
    void emArrayClear();
    void emArrayMovePushBack(cEnemyHuman *em);
    cEnemyHuman *emArrayMoveBegin();
    cEnemyHuman *emArrayMoveEnd();
    int emArrayMoveSize();
    void emArrayMoveClear();
    void emArrayMoveErase(cEnemyHuman *em);
    void efmArrayPushBack(cObj *obj);
    cObj **efmArrayBegin();
    cObj **efmArrayEnd();
    int efmArraySize();
    void efmArrayClear();
    int getExpRate();
    int get_WepeID(eEmId id, eArmyId army);
    void setExpItem(cEnemyHuman *em, int exp);
    int ck_DemonArmy(s16 side);
    int ckR010EmComData();
    void setBukaAtk(u16 time);
    void addDevilModeNum();
    void subDevilModeNum();
    cEmCtrl() {}
    virtual ~cEmCtrl() {}
    void freeRootFile()
    {
        if (rootFile) {
            Memory.freeHeap(rootFile, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/cEmCtrl.h", 352);
            rootFile = NULL;
        }
    }

    cYarare *yarareWork;                 /* 0x000 */
    u32 yarareWorkNum;                   /* 0x004 */
    OBA_SUB *obaSubWork;                 /* 0x008 */
    u32 obaSubWorkNum;                   /* 0x00C */
    cRoot root;                          /* 0x010 */
    void *rootFile;                      /* 0x138: the routes of the stage */
    EM_EXT emExt[EM_TYPE_NUM];           /* 0x13C: by EM_TYPE */
    EM_DIFFICULTY_RATE difficultyRate[4]; /* 0x9C4: by cGame::GetRealDifficulty() */
    u8 footSeNum;                        /* 0xC94: number of steps heard in this frame */
    u8 comboItemOn;                      /* 0xC95: 1 = an item for a combo was given in this frame */
    u8 field_0xc96[0x2];                 /* 0xC96: padding */
    cPl *emPlPtr[EM_PL_MAX];             /* 0xC98: the characters of emPl */
    u32 emPlNum;                         /* 0xCC0 */
    cEmGroupInfo::EM_GROUP_INFO *actGroup[10]; /* 0xCC4: the groups whose models are in memory */
    u32 actGroupNum;                     /* 0xCEC */
    EM_PL_WORK emPl[EM_PL_MAX];          /* 0xCF0 */
    int searchTurn;                      /* 0xD68: 0 to 7: which enemies may look for a target in this frame */
    cListCtrl<EM_MOVEING> umaList;       /* 0xD6C: the horses and objects of this frame, for the camera */
    int attackWait;                      /* 0xD7C: frames until the next man with a hammer may attack (cEm20) */
    u32 basaraUpNum;                     /* 0xD80: number of drawn enemies with a basaraUpKeizokuTime */
    u32 comboRank;                       /* 0xD84: the combo of the player: 1 = 100 hits, 2 = 200 ... 4 */
    u32 comboRankOld;                    /* 0xD88: comboRank in the previous frame */
    int field_0xd8c;                     /* 0xD8C: only set to 0 */
    int field_0xd90;                     /* 0xD90: only set to 0 */
    u32 devilModeNum;                    /* 0xD94: number of enemies in devil mode */
    int devilModeWait;                   /* 0xD98: frames until the next enemy can enter it */
    int nameTekiNum;                     /* 0xD9C: number of unit leaders with a nameId from 0 to 9 (ckNameTekiBusyou); never read */
    int nameEmDieNum;                    /* 0xDA0: number of such leaders defeated; the 4th and the 8th cause a message */
    int friendNaviNum;                   /* 0xDA4: number of units of the player's side that are on the map at the end */
    int field_0xda8;                     /* 0xDA8: only set to 0 */
    int tekiBossNum;                     /* 0xDAC: number of enemy units whose leader has a name; never read */
    u32 bossDieNum;                      /* 0xDB0: number of enemy unit leaders with a name that are defeated */
    u32 battleNumMax;                    /* 0xDB4: maximum number of enemies that attack at once */
    int attackInterval;                  /* 0xDB8: an enemy can start an attack once in this many frames */
    u32 comboItemNum;                    /* 0xDBC: number of weapons given for combos of 400 hits, at most 10 */
    u16 friendEmPlNum;                   /* 0xDC0: number of allied playable characters shown in this frame */
    u16 tekiEmPlNum;                     /* 0xDC2: the same for enemies */
    s16 dmEmTime;                        /* 0xDC4: frames for which dmEmId is still remembered */
    u8 field_0xdc6[0x2];                 /* 0xDC6: padding */
    u32 dmEmId;                          /* 0xDC8: the EM_INFO::emId of the last enemy playable character that the player hit, -1 = none */
    f32 camFadeDist;                     /* 0xDCC: enemies farther from the camera than this fade out, nearer ones fade in */
    u32 emTypeConv;                      /* 0xDD0: what convEmType() does */
    SET_YARARE setYarare[SET_YARARE_MAX]; /* 0xDD4 */
    int setYarareNum;                    /* 0xF8C */
    u32 seBankNo;                        /* 0xF90 */
    u32 dmSeBankNo;                      /* 0xF94: the sounds of hits */
    s8 attackSeWait[3];                  /* 0xF98: frames until call_Attack_SE() plays a sound again, for each of its three */
    s8 dmSeWait;                         /* 0xF9B: frames until call_DmCheck_SE() plays a sound again */
    s8 guardSeWait;                      /* 0xF9C: frames until call_Guard_SE() plays a sound again */
    u8 attackRate;                       /* 0xF9D: added to EM_EXT::atkFreq: how often enemies attack */
    u8 field_0xf9e[0x2];                 /* 0xF9E: padding */
    int plWaitTime;                      /* 0xFA0: frames in which the player has not fought */
    u8 *firstZakoOn;                     /* 0xFA4: only while the battle is loaded: which soldiers it needs */
    cEmOrigin *zakoOrigin;               /* 0xFA8: the soldiers of this battle, for copying */
    u32 zakoOriginNum;                   /* 0xFAC */
    cEmOrigin *wepOrigin;                /* 0xFB0: their weapons */
    u32 wepOriginNum;                    /* 0xFB4 */
    u16 firstTamaNum;                    /* 0xFB8 */
    u8 field_0xfba[0x2];                 /* 0xFBA: padding */
    int *firstTama;                      /* 0xFBC: only while the battle is loaded: eEmId of the projectiles of the player */
    UMA_SET uma[UMA_MAX];                /* 0xFC0 */
    u32 umaNum;                          /* 0x104C */
    int epTexNoFreeNum;                  /* 0x1050: number of weapon textures that go to HEAP_TEXTURE first, before those of epTexData */
    u32 emDrawMax;                       /* 0x1054: maximum number of enemies drawn at once */
    u32 emDrawNum;                       /* 0x1058: number of enemies drawn in this frame */
    int emDrawMaxAdd;                    /* 0x105C: added to emDrawMax, 0 or less: playable characters take some of the slots */
    u32 emDrawNumOld;                    /* 0x1060: emDrawNum in the previous frame */
    u8 field_0x1064[0x4];                /* 0x1064: not used */
    u8 criticalRate;                     /* 0x1068: in percent */
    s8 friendAtkNum;                     /* 0x1069: number of allies with EMBASEFLG_TARGET_PL that attack, at most 20; never read */
    s8 bukaAtkOn;                        /* 0x106A: 1 = a general has ordered his men to attack together */
    u8 bukaAtkStart;                     /* 0x106B: set for one frame when bukaAtkTime has ended */
    s16 bukaAtkTime;                     /* 0x106C: frames until they attack */
    s8 bukaAtkKind;                      /* 0x106E: 0 or 1, chosen at random */
    u8 field_0x106f[0x1];                /* 0x106F: padding */
    int epTexDataNum;                    /* 0x1070: number of textures of both kinds */
    void *epTexData[EP_TEX_MAX];         /* 0x1074: textures of the weapons of the characters of emPl, freed at the end */
    f32 criticalDmRate;                  /* 0x10EC */
    u32 groupNumMax;                     /* 0x10F0: number of groups of this battle, including 25 that can appear later */
    cObj *emArray[EM_ARRAY_MAX];         /* 0x10F4: the objects that are drawn, filled again every frame */
    int emArrayNum;                      /* 0x1284 */
    cObj *efmArray[EFM_ARRAY_MAX];       /* 0x1288: effect models that are drawn after them, all as transparent */
    int efmArrayNum;                     /* 0x12D8 */
    cListCtrl<cEnemyHuman> emMoveList;   /* 0x12DC: every enemy and ally with a model, emArrayMove...() */
    EM_MOVEING moveWork[MOVE_MAX];       /* 0x12EC */
    u32 moveWorkNum;                     /* 0x15B0 */
    cListCtrl<EM_MOVEING> moveList;      /* 0x15B4: the same in the order of emCamSort() */
    EM_MOVEING umaWork[50];              /* 0x15C4: for umaList */
    int umaWorkNum;                      /* 0x181C */
    /* 0x1820: virtual table */
    /* size 0x1824 or more */
};

extern cEmCtrl EmCtrl;

/* The sound bank with the voices of the enemies. */
inline u32 voiceBank()
{
    return EmCtrl.seBankNo;
}

/* The soldiers have waited long enough after the order of their general (cEmCtrl::setBukaAtk). */
inline u16 isBukaAtkReady(cEmCtrl &ctrl)
{
    if (ctrl.bukaAtkTime > 0)
        return 0;
    return 1;
}

/* The soldiers attack together in this frame. */
inline u16 isBukaAtkStart(cEmCtrl *ctrl)
{
    return (s8)ctrl->bukaAtkStart;
}

/* The eEmId of a character of one of the 14 armies. */
#define ARMY_EM_ID(army, no) (22 + (army) * 42 + (no))

/* A weapon of a character. */
struct PL_WEP_DATA
{
    u32 id;      /* 0x00: eEmId */
    u32 mdbNo;   /* 0x04: the numbers of its files, FILE_NONE = no files */
    u32 t32No;   /* 0x08 */
    u32 pkmNo;   /* 0x0C */
    u32 pksNo;   /* 0x10 */
    u32 dllFile; /* 0x14: its module, FILE_NONE = in the module of the character */
};

/* The motions of a soldier. */
struct EM_MOTION_DATA
{
    u32 pkmNo; /* 0x00 */
    u32 pksNo; /* 0x04 */
};

/* The files of one character. */
struct EM_LOAD_DATA
{
    u32 mdbNo;      /* 0x00: its model */
    u32 t32No;      /* 0x04 */
    u32 motionKind; /* 0x08: index in Em_motion_data_tbl */
};

/* The soldiers of a group. */
struct GROUP_ID_TBL
{
    u8 no;       /* 0x00: index in the table */
    u8 emNum;    /* 0x01 */
    u16 emId[5]; /* 0x02: eEmId, or a soldier's kind for getEmId() */
};

/* The weapon of an enemy who is a playable character, by the difficulty. */
struct EM_WEP_TBL
{
    u8 wepKind;  /* 0x00 */
    u8 wepLevel; /* 0x01 */
};

extern PL_WEP_DATA Pl00_wep_data_tbl[11]; /* 0x2A9030: the weapons of this character */
extern PL_WEP_DATA Pl01_wep_data_tbl[28]; /* 0x2A9138 */
extern PL_WEP_DATA Pl02_wep_data_tbl[12]; /* 0x2A93D8 */
extern PL_WEP_DATA Pl03_wep_data_tbl[13]; /* 0x2A94F8 */
extern PL_WEP_DATA Pl04_wep_data_tbl[11]; /* 0x2A9630 */
extern PL_WEP_DATA Pl05_wep_data_tbl[6]; /* 0x2A9738 */
extern PL_WEP_DATA Pl06_wep_data_tbl[13]; /* 0x2A97C8 */
extern PL_WEP_DATA Pl07_wep_data_tbl[8]; /* 0x2A9900 */
extern PL_WEP_DATA Pl08_wep_data_tbl[7]; /* 0x2A99C0 */
extern PL_WEP_DATA Pl09_wep_data_tbl[15]; /* 0x2A9A68 */
extern PL_WEP_DATA Pl10_wep_data_tbl[8]; /* 0x2A9BD0 */
extern PL_WEP_DATA Pl11_wep_data_tbl[11]; /* 0x2A9C90 */
extern PL_WEP_DATA Pl12_wep_data_tbl[7]; /* 0x2A9D98 */
extern PL_WEP_DATA Pl13_wep_data_tbl[9]; /* 0x2A9E40 */
extern PL_WEP_DATA Pl14_wep_data_tbl[13]; /* 0x2A9F18 */
extern PL_WEP_DATA Pl15_wep_data_tbl[15]; /* 0x2AA050 */
extern PL_WEP_DATA Pl16_wep_data_tbl[2]; /* 0x2AA1B8 */
extern PL_WEP_DATA Pl17_wep_data_tbl[1]; /* 0x2AA1E8 */
extern PL_WEP_DATA Pl18_wep_data_tbl[1]; /* 0x2AA200 */
extern PL_WEP_DATA Pl19_wep_data_tbl[1]; /* 0x2AA218 */
extern PL_WEP_DATA Pl20_wep_data_tbl[1]; /* 0x2AA230 */
extern PL_WEP_DATA *Pl_wep_data_tbl[22]; /* 0x2AA248: the weapons of each character */
extern u8 EmPlWepSlctTbl[9][22][2]; /* 0x2AA2A0 */
extern int EmPlRyuhaSelTbl[22][2]; /* 0x2AA430: the special attacks of each character that is not the player */
extern EM_MOTION_DATA Em_motion_data_tbl[4]; /* 0x2AA4E0 */
extern EM_LOAD_DATA Em_load_data_tbl[14][42]; /* 0x2AA500: the soldiers of each army */
extern f32 Fever_damage_rate_tbl[11]; /* 0x2AC090: by cEmCtrl::emTypeConv */
extern EM_WEP_TBL EmWepTbl[4]; /* 0x2AC0C0 */
extern f32 em_alpha_add_dist[36]; /* 0x2AC0C8: by cRoom::scrNo */
extern u8 noload_epl_wep_tex_heap_obj_ofs[40]; /* 0x2AC158: by cGame::roomNo */
extern u32 g_emDrawMaxTbl[20]; /* 0x2AC180: by cGame::roomNo */
extern GROUP_ID_TBL Group_id_tbl[92]; /* 0x2AC1D0 */
extern u8 pl00MikataIdTbl[20][2]; /* 0x2AC620: the allies of this player in each room, for cEmCtrl::getEmId() */
extern u8 pl01MikataIdTbl[20][2]; /* 0x2AC648 */
extern u8 pl02MikataIdTbl[20][2]; /* 0x2AC670 */
extern u8 pl03MikataIdTbl[20][2]; /* 0x2AC698 */
extern u8 pl04MikataIdTbl[20][2]; /* 0x2AC6C0 */
extern u8 pl05MikataIdTbl[20][2]; /* 0x2AC6E8 */
extern u8 pl06MikataIdTbl[20][2]; /* 0x2AC710 */
extern u8 pl07MikataIdTbl[20][2]; /* 0x2AC738 */
extern u8 pl08MikataIdTbl[20][2]; /* 0x2AC760 */
extern u8 pl09MikataIdTbl[20][2]; /* 0x2AC788 */
extern u8 pl10MikataIdTbl[20][2]; /* 0x2AC7B0 */
extern u8 pl11MikataIdTbl[20][2]; /* 0x2AC7D8 */
extern u8 pl12MikataIdTbl[20][2]; /* 0x2AC800 */
extern u8 pl13MikataIdTbl[20][2]; /* 0x2AC828 */
extern u8 pl14MikataIdTbl[20][2]; /* 0x2AC850 */
extern u8 pl15MikataIdTbl[20][2]; /* 0x2AC878 */
extern u8 (*MikataBusyouIdTbl[22])[2]; /* 0x2AC8A0: these lists by cGame::playerNo */

#endif
