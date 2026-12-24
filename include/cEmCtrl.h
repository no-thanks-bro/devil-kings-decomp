#ifndef CEMCTRL_H
#define CEMCTRL_H

#include "cEnemy.h"
#include "cEmGroupInfo.h"
#include "cMemory.h"
#include "cListCtrl.h"
#include "cObj.h"
#include "cRoot.h"
#include "main.h"
#include "types.h"
#include "vec.h"

class EM_MOVEING;
struct OBA_SUB;
struct SEARCH_TOBI_TARGET_DATA;
struct _PLAYER_PARAM;
class cEmBase;
class cEmOrigin;
class cEnemyHuman;
class cPl;
class cYarare;

enum eArmyId
{
    eArmyId_0
};

struct OBA_SUB
{
    VEC field_0x00; /* 0x000 ? */
    VEC field_0x10;      /* 0x010 ? */
    u8 field_0x20[0x10]; /* 0x020 */
    int field_0x30;      /* 0x030 */
    u16 field_0x34;      /* 0x034 ? */
    u16 field_0x36;      /* 0x036 ? */
    u8 field_0x38[0x8];  /* 0x038 */
    int field_0x40;      /* 0x040 */
    /* size 0x50 or more */
};

struct SEARCH_TOBI_TARGET_DATA
{
    f32 field_0x00; /* 0x000 ? */
    f32 field_0x04; /* 0x004 ? */
    /* size 0x8 or more */
};

class cEmOrigin : public cObj
{
public:
    virtual void Initialize() {}
    virtual void Main() {}
    virtual void Release() {}
    virtual void setId(eEmId a) { id = a; }
    virtual int getId() const { return id; }

    int field_0x340;     /* 0x340 */
    int field_0x344;     /* 0x344 */
    int field_0x348;     /* 0x348 ? */
    int field_0x34c;     /* 0x34C ? */
    int id;              /* 0x350 */
    u8 field_0x354[0xC]; /* 0x354 */
    /* size 0x360 or more */
};

/* A thing of the scenery that can be hit, such as a door. */
class SET_YARARE
{
public:
    void createYarareAtWork(f32, f32, f32, f32);
    void freeYarareAtWork();
    virtual ~SET_YARARE() {}

    int field_0x00;      /* 0x000 ? */
    int wait;            /* 0x004: GUESS: frames until it can be hit again */
    int hit;             /* 0x008 */
    int kind;            /* 0x00C */
    int hp;              /* 0x010 */
    f32 damage;          /* 0x014: GUESS */
    f32 field_0x18;      /* 0x018 ? */
    int field_0x1c;      /* 0x01C ? */
    u8 field_0x20[0x2];  /* 0x020 */
    u16 field_0x22;      /* 0x022 ? */
    u32 hitFlag;         /* 0x024: GUESS: who has hit it, 0x10000 = an enemy */
    u8 field_0x28;       /* 0x028 ? */
    u8 field_0x29;       /* 0x029 ? */
    u8 field_0x2a;       /* 0x02A ? */
    u8 field_0x2b[0x25]; /* 0x02B */
    cYarare *field_0x50; /* 0x050 */
    /* 0x054: virtual table */
    /* size 0x58 */
};

/* All enemies that are in memory. */
class cEmCtrl
{
public:
    SET_YARARE *crateSetYarare(int hp, u32 kind);
    void getEmPlId(u8, u8);
    int convEmType(u32, u32);
    int getEmSetEmId(s16, u32, u32, u32);
    void EmSetDataLoad(u8, u8);
    void em_param_load();
    void Em_release();
    void Em_work_relase();
    void Em_initialize();
    void umaRide(u32 emId, u32 umaId);
    void umaOri(u32 emId, u32 umaId);
    void Em_array_init();
    cYarare *getYarareWork();
    void freeYarareWork(cYarare *);
    cEmCtrl *getObaSub();
    void freeObaSubWork(OBA_SUB *);
    int getPlIdFromWepId(eEmId);
    cPl *CreateEm(eEmId, u8);
    int getEmWorkType(eEmId);
    cEmOrigin *CreateEm_ZakoWep(eEmId, cEmOrigin *);
    void CopyEm_Zako(eEmId, cEnemy *);
    int ckCopyMotoWork(eEmId);
    int getArmyWeapon(eArmyId);
    int ckPartsWorkNum(u32);
    cEnemy *CreateEmWepE(eEmId id);
    void EmWepWorkDel(cEnemy *em);
    void EmWepWorkFree();
    void EnemyInit(cEmBase *, u32);
    void emSE_Init(cEmBase *);
    void emArrayInit();
    void emDrawClipCk(cEnemyHuman *);
    cEnemyHuman *ckPlUma(cPl *, u32 *);
    void emCamSort();
    void emClipOutCk(cEnemyHuman *);
    void EmDrawMaxCtrl();
    void EmMove();
    int EmMoveCore(cEnemyHuman *);
    void EmMovePreparation();
    int isDrawPositionNowAndOld(cEnemyHuman *);
    void EmMdlMove();
    cEnemyHuman *EmSearchNear(cEnemyHuman &, u32, f32 &);
    void EmDist(cEnemy &, cEnemy &); /* return type ? */
    int getNowEmNum();
    int getEmId(u32, u32);
    int retLife(u32);
    void EmArmyOnlyEmWepLoad(eArmyId);
    void EmDefaultEmWepLoad();
    void EmDataLoad(u32);
    void EmDataSetup(cEnemy *);
    void EmDataSetup_ZAKO(cEmOrigin *, int);
    cEnemyHuman *SearchTobiTarget(cEnemy &, SEARCH_TOBI_TARGET_DATA &, u16 &, u8);
    int getBlockNo(f32 *pos);
    int em_clip_ck(cEnemyHuman *);
    void call_Attack_SE(f32 *, eEmId);
    int call_DmCheck_SE(f32 *pos, u32 bankNo, u32 no, u8 a);
    void call_Guard_SE(f32 *, u32, u32);
    void countdown_SE_Count();
    int setWepIdData(u16 *, u32, u8, u8, u8);
    int setBuffWepId(u16 *, int, u16);
    int checkSameWepId(u16 *, int, u16);
    void setEmMoveBlock();
    void move_FirstCreate_PlTama();
    void set_FirstCreate_PlTama(eEmId);
    void initFirstCreate_PlTama();
    void endFirstCreate_PlTama();
    void initFirstCreate();
    void endFirstCreate();
    void setFirstCreate(eEmId);
    void moveFirstCreate();
    int ck_WepeUse(eEmId, eArmyId, eArmyId);
    f32 getFeverDamageRate();
    void emArrayPushBack(cObj *);
    int emArrayBegin();
    cEmCtrl *emArrayEnd();
    int emArraySize();
    void emArrayClear();
    void emArrayMovePushBack(cEnemyHuman *);
    cEnemyHuman *emArrayMoveBegin();
    cEnemyHuman *emArrayMoveEnd();
    int emArrayMoveSize();
    void emArrayMoveClear();
    void emArrayMoveErase(cEnemyHuman *);
    void efmArrayPushBack(cObj *);
    int efmArrayBegin();
    cEmCtrl *efmArrayEnd();
    int efmArraySize();
    void efmArrayClear();
    int getExpRate();
    int get_WepeID(eEmId, eArmyId);
    void setExpItem(cEnemyHuman *, int);
    int ck_DemonArmy(s16);
    int ckR010EmComData();
    void setBukaAtk(u16);
    void addDevilModeNum();
    void subDevilModeNum();
    virtual ~cEmCtrl() {}
    void freeRootFile()
    {
        if (rootFile)
        {
            Memory.freeHeap(rootFile, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/cEmCtrl.h", 352);
            rootFile = NULL;
        }
    }

    cEnemyHuman *field_0x00;             /* 0x000 */
    cEmCtrl *field_0x04;                 /* 0x004 */
    cEmCtrl *field_0x08;                 /* 0x008 */
    int field_0x0c;                      /* 0x00C */
    cRoot root;                          /* 0x010 */
    void *rootFile;                      /* 0x138: the paths of the stage */
    f32 field_0x13c;                     /* 0x13C ? */
    u8 field_0x140[0x4];                 /* 0x140 */
    f32 field_0x144;                     /* 0x144 ? */
    u8 field_0x148[0x4];                 /* 0x148 */
    int field_0x14c;                     /* 0x14C ? */
    u8 field_0x150[0x4];                 /* 0x150 */
    int field_0x154;                     /* 0x154 ? */
    u8 field_0x158[0x4];                 /* 0x158 */
    int field_0x15c;                     /* 0x15C ? */
    u8 field_0x160;                      /* 0x160 ? */
    u8 field_0x161[0x3];                 /* 0x161 */
    int field_0x164;                     /* 0x164 ? */
    u8 field_0x168[0x4];                 /* 0x168 */
    int field_0x16c;                     /* 0x16C ? */
    f32 field_0x170;                     /* 0x170 ? */
    int field_0x174;                     /* 0x174 ? */
    f32 field_0x178;                     /* 0x178 ? */
    u8 field_0x17c[0x18];                /* 0x17C */
    u8 field_0x194[728];                 /* 0x194 ?: 14 of 0x34 bytes, u8 first in each */
    u8 field_0x46c[0x20];                /* 0x46C */
    int field_0x48c;                     /* 0x48C ? */
    u8 field_0x490[0x50];                /* 0x490 */
    u8 field_0x4e0[264];                 /* 0x4E0 ?: 3 of 0x58 bytes, void* first in each */
    u8 field_0x5e8[0x34];                /* 0x5E8 */
    f32 field_0x61c;                     /* 0x61C ? */
    u8 field_0x620[0x238];               /* 0x620 */
    int field_0x858;                     /* 0x858 ? */
    u8 field_0x85c[0x30];                /* 0x85C */
    int field_0x88c;                     /* 0x88C ? */
    u8 field_0x890[0x134];               /* 0x890 */
    int field_0x9c4;                     /* 0x9C4 ? */
    u8 field_0x9c8[0x4];                 /* 0x9C8 */
    int field_0x9cc;                     /* 0x9CC ? */
    u8 field_0x9d0[0x4];                 /* 0x9D0 */
    int field_0x9d4;                     /* 0x9D4 ? */
    u8 field_0x9d8[0x4];                 /* 0x9D8 */
    u8 field_0x9dc[64];                  /* 0x9DC ?: 2 of 0x20 bytes, int first in each */
    u8 field_0xa1c[0x14];                /* 0xA1C */
    f32 field_0xa30;                     /* 0xA30 ? */
    u8 field_0xa34[0x20];                /* 0xA34 */
    f32 field_0xa54;                     /* 0xA54 ? */
    u8 field_0xa58[0x190];               /* 0xA58 */
    u8 field_0xbe8[168];                 /* 0xBE8 ?: 14 of 0xc bytes, int first in each */
    u8 field_0xc90[0x4];                 /* 0xC90 */
    u8 field_0xc94;                      /* 0xC94 */
    u8 comboItemOn;                      /* 0xC95: an item for a combo was given in this frame */
    u8 field_0xc96[0x2];                 /* 0xC96 */
    cPl *field_0xc98[10];                /* 0xC98 ? */
    int field_0xcc0;                     /* 0xCC0 */
    cEmGroupInfo::EM_GROUP_INFO *actGroup[10]; /* 0xCC4: the groups whose models are in memory */
    u32 actGroupNum;                     /* 0xCEC */
    int field_0xcf0;                     /* 0xCF0 */
    int field_0xcf4;                     /* 0xCF4 ? */
    u16 field_0xcf8;                     /* 0xCF8 */
    u8 field_0xcfa;                      /* 0xCFA */
    u8 field_0xcfb;                      /* 0xCFB */
    u8 field_0xcfc[96];                  /* 0xCFC ?: 8 of 0xc bytes, int first in each */
    int field_0xd5c;                     /* 0xD5C ? */
    u8 field_0xd60[0x8];                 /* 0xD60 */
    int searchTurn;                      /* 0xD68: 0 to 7: whose turn it is to look for a target */
    cListCtrl<EM_MOVEING> field_0xd6c;   /* 0xD6C */
    int field_0xd7c;                     /* 0xD7C */
    int field_0xd80;                     /* 0xD80 */
    int field_0xd84;                     /* 0xD84 */
    int field_0xd88;                     /* 0xD88 */
    int field_0xd8c;                     /* 0xD8C ? */
    int field_0xd90;                     /* 0xD90 ? */
    int field_0xd94;                     /* 0xD94 */
    int field_0xd98;                     /* 0xD98 */
    int field_0xd9c;                     /* 0xD9C */
    int field_0xda0;                     /* 0xDA0 */
    int field_0xda4;                     /* 0xDA4 */
    int field_0xda8;                     /* 0xDA8 ? */
    int field_0xdac;                     /* 0xDAC */
    int field_0xdb0;                     /* 0xDB0 */
    int field_0xdb4;                     /* 0xDB4 */
    int field_0xdb8;                     /* 0xDB8 */
    u32 comboItemNum;                    /* 0xDBC: how often there was an item for 400 blows */
    u16 field_0xdc0;                     /* 0xDC0 */
    u16 field_0xdc2;                     /* 0xDC2 */
    s16 field_0xdc4;                     /* 0xDC4 ? */
    u8 field_0xdc6[0x2];                 /* 0xDC6 */
    int field_0xdc8;                     /* 0xDC8 */
    f32 field_0xdcc;                     /* 0xDCC */
    int field_0xdd0;                     /* 0xDD0 */
    SET_YARARE field_0xdd4;              /* 0xDD4 */
    SET_YARARE field_0xe2c[3];           /* 0xE2C */
    int field_0xf34;                     /* 0xF34 ? */
    u8 field_0xf38[0x50];                /* 0xF38 */
    void *field_0xf88;                   /* 0xF88 */
    int field_0xf8c;                     /* 0xF8C */
    u32 seBankNo;                        /* 0xF90 */
    u32 dmSeBankNo;                      /* 0xF94: the sounds of blows */
    s8 field_0xf98;                      /* 0xF98 ? */
    s8 field_0xf99;                      /* 0xF99 ? */
    s8 field_0xf9a;                      /* 0xF9A ? */
    s8 field_0xf9b;                      /* 0xF9B ? */
    s8 field_0xf9c;                      /* 0xF9C ? */
    u8 field_0xf9d;                      /* 0xF9D */
    u8 field_0xf9e[0x2];                 /* 0xF9E */
    int field_0xfa0;                     /* 0xFA0 */
    int field_0xfa4;                     /* 0xFA4 */
    void *field_0xfa8;                   /* 0xFA8 ? */
    int field_0xfac;                     /* 0xFAC */
    void *field_0xfb0;                   /* 0xFB0 ? */
    int field_0xfb4;                     /* 0xFB4 */
    u16 field_0xfb8;                     /* 0xFB8 */
    u8 field_0xfba[0x2];                 /* 0xFBA */
    int field_0xfbc;                     /* 0xFBC */
    void *field_0xfc0;                   /* 0xFC0 ? */
    int field_0xfc4;                     /* 0xFC4 */
    int field_0xfc8;                     /* 0xFC8 */
    u8 field_0xfcc;                      /* 0xFCC ? */
    u8 field_0xfcd[0x3];                 /* 0xFCD */
    cPl *field_0xfd0;                    /* 0xFD0 ? */
    u8 field_0xfd4[0x4];                 /* 0xFD4 */
    u8 field_0xfd8[100];                 /* 0xFD8 ?: 5 of 0x14 bytes, int first in each */
    int field_0x103c;                    /* 0x103C ? */
    u8 field_0x1040[0xC];                /* 0x1040 */
    int field_0x104c;                    /* 0x104C */
    int field_0x1050;                    /* 0x1050 */
    u32 emDrawMax;                       /* 0x1054: how many enemies are drawn at once */
    int field_0x1058;                    /* 0x1058 */
    int field_0x105c;                    /* 0x105C */
    int field_0x1060;                    /* 0x1060 */
    u8 field_0x1064[0x4];                /* 0x1064 */
    u8 criticalRate;                     /* 0x1068: in percent */
    u8 field_0x1069;                     /* 0x1069 */
    s8 field_0x106a;                     /* 0x106A */
    u8 field_0x106b;                     /* 0x106B */
    s16 field_0x106c;                    /* 0x106C ? */
    s8 field_0x106e;                     /* 0x106E */
    u8 field_0x106f[0x1];                /* 0x106F */
    int field_0x1070;                    /* 0x1070 */
    _PLAYER_PARAM *field_0x1074;         /* 0x1074 ? */
    int field_0x1078[28];                /* 0x1078 ? */
    int field_0x10e8;                    /* 0x10E8 ? */
    f32 criticalDmRate;                  /* 0x10EC */
    int field_0x10f0;                    /* 0x10F0 */
    cObj *field_0x10f4[100];             /* 0x10F4 ? */
    int field_0x1284;                    /* 0x1284 */
    cObj *field_0x1288[20];              /* 0x1288 ? */
    int field_0x12d8;                    /* 0x12D8 */
    cListCtrl<cEnemyHuman> field_0x12dc; /* 0x12DC */
    u8 field_0x12ec[0x2C4];              /* 0x12EC */
    int field_0x15b0;                    /* 0x15B0 ? */
    cListCtrl<EM_MOVEING> field_0x15b4;  /* 0x15B4 */
    u8 field_0x15c4[0x258];              /* 0x15C4 */
    int field_0x181c;                    /* 0x181C */
    /* 0x1820: virtual table */
    /* size 0x1824 or more */
};

extern cEmCtrl EmCtrl;

/* The files of one character. */
struct EM_LOAD_DATA
{
    u32 mdbNo; /* 0x00: its model */
    u8 field_0x04[0x8];
};

/* The soldiers of a group. */
struct GROUP_ID_TBL
{
    u8 field_0x00;
    u8 emNum; /* 0x01 */
    u8 field_0x02[0xA];
};

extern u8 Pl00_wep_data_tbl[0x108]; /* 0x2A9030 ? */
extern u8 Pl01_wep_data_tbl[0x2A0]; /* 0x2A9138 ? */
extern u8 Pl02_wep_data_tbl[0x120]; /* 0x2A93D8 ? */
extern u8 Pl03_wep_data_tbl[0x138]; /* 0x2A94F8 ? */
extern u8 Pl04_wep_data_tbl[0x108]; /* 0x2A9630 ? */
extern u8 Pl05_wep_data_tbl[0x90]; /* 0x2A9738 ? */
extern u8 Pl06_wep_data_tbl[0x138]; /* 0x2A97C8 ? */
extern u8 Pl07_wep_data_tbl[0xC0]; /* 0x2A9900 ? */
extern u8 Pl08_wep_data_tbl[0xA8]; /* 0x2A99C0 ? */
extern u8 Pl09_wep_data_tbl[0x168]; /* 0x2A9A68 ? */
extern u8 Pl10_wep_data_tbl[0xC0]; /* 0x2A9BD0 ? */
extern u8 Pl11_wep_data_tbl[0x108]; /* 0x2A9C90 ? */
extern u8 Pl12_wep_data_tbl[0xA8]; /* 0x2A9D98 ? */
extern u8 Pl13_wep_data_tbl[0xD8]; /* 0x2A9E40 ? */
extern u8 Pl14_wep_data_tbl[0x138]; /* 0x2A9F18 ? */
extern u8 Pl15_wep_data_tbl[0x168]; /* 0x2AA050 ? */
extern u8 Pl16_wep_data_tbl[0x30]; /* 0x2AA1B8 ? */
extern u8 Pl17_wep_data_tbl[0x18]; /* 0x2AA1E8 ? */
extern u8 Pl18_wep_data_tbl[0x18]; /* 0x2AA200 ? */
extern u8 Pl19_wep_data_tbl[0x18]; /* 0x2AA218 ? */
extern u8 Pl20_wep_data_tbl[0x18]; /* 0x2AA230 ? */
extern int Pl_wep_data_tbl[22]; /* 0x2AA248 ? */
extern u8 EmPlWepSlctTbl[0x190]; /* 0x2AA2A0 ? */
extern u8 EmPlRyuhaSelTbl[0xD0]; /* 0x2AA430 ? */
extern EM_LOAD_DATA Em_load_data_tbl[14][42]; /* 0x2AA500 ? */
extern u8 Fever_damage_rate_tbl[0x30]; /* 0x2AC090 ? */
extern u8 EmWepTbl[0x8]; /* 0x2AC0C0 ? */
extern u8 em_alpha_add_dist[0x90]; /* 0x2AC0C8 ? */
extern u8 noload_epl_wep_tex_heap_obj_ofs[0x28]; /* 0x2AC158 ? */
extern u8 g_emDrawMaxTbl[0x50]; /* 0x2AC180 ? */
extern GROUP_ID_TBL Group_id_tbl[92]; /* 0x2AC1D0 ? */
extern u8 pl00MikataIdTbl[0x28]; /* 0x2AC620 ? */
extern u8 pl01MikataIdTbl[0x28]; /* 0x2AC648 ? */
extern u8 pl02MikataIdTbl[0x28]; /* 0x2AC670 ? */
extern u8 pl03MikataIdTbl[0x28]; /* 0x2AC698 ? */
extern u8 pl04MikataIdTbl[0x28]; /* 0x2AC6C0 ? */
extern u8 pl05MikataIdTbl[0x28]; /* 0x2AC6E8 ? */
extern u8 pl06MikataIdTbl[0x28]; /* 0x2AC710 ? */
extern u8 pl07MikataIdTbl[0x28]; /* 0x2AC738 ? */
extern u8 pl08MikataIdTbl[0x28]; /* 0x2AC760 ? */
extern u8 pl09MikataIdTbl[0x28]; /* 0x2AC788 ? */
extern u8 pl10MikataIdTbl[0x28]; /* 0x2AC7B0 ? */
extern u8 pl11MikataIdTbl[0x28]; /* 0x2AC7D8 ? */
extern u8 pl12MikataIdTbl[0x28]; /* 0x2AC800 ? */
extern u8 pl13MikataIdTbl[0x28]; /* 0x2AC828 ? */
extern u8 pl14MikataIdTbl[0x28]; /* 0x2AC850 ? */
extern u8 pl15MikataIdTbl[0x28]; /* 0x2AC878 ? */
extern u8 MikataBusyouIdTbl[0x58]; /* 0x2AC8A0 ? */

#endif
