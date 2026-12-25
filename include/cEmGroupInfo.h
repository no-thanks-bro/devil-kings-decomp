#ifndef CEMGROUPINFO_H
#define CEMGROUPINFO_H

#include "cBlock.h"
#include "cBlockRoot.h"
#include "cListCtrl.h"
#include "cSetGene.h"
#include "types.h"
#include "vec.h"
#include "vector.h"

class cEmWep;
class cEnemyHuman;

/* The place of a member in its group, seen from the leader. */
extern f32 EmGroupSetType[4][5][2]; /* x and z */

/* How long the side of a square of the stage is (cEmGroupInfo::BLOCK_NUM of them in a row). */
#define STAGE_BLOCK_SIZE 200.0f

/* For Event_RootStart_Unit(): the unit goes as fast as the file of the ways says. */
#define ROOT_SPEED_DEFAULT 10000.0f

/* A unit as the file of the stage describes it. */
struct _EM_UNIT_DATA
{
    int unitNo;            /* 0x00 */
    u8 field_0x04[0x2];    /* 0x04: not used */
    u16 groupNum;          /* 0x06: how many groups it has */
    s16 side;              /* 0x08: UNIT_SIDE */
    s16 noDisp;            /* 0x0A: it comes up later */
    u8 turnUnit[4];        /* 0x0C: units + 1 that can come over to the other side when its leader is beaten */
    int dieTime;           /* 0x10: seconds in the file, then frames; -1 = no limit */
    u8 field_0x14[0x38];   /* 0x14: not used */
};

/* A group in this file; the groups of a unit follow it. */
struct _EM_GROUP_DATA
{
    f32 pos[3];            /* 0x00 */
    f32 angle;             /* 0x0C */
    s16 groupId;           /* 0x10: which soldiers it has (Group_id_tbl) */
    u16 formation;         /* 0x12: EmGroupSetType */
    s8 umaOn[5];           /* 0x14: the member sits on a horse */
    s16 nameId[5];         /* 0x1A: -1 = a soldier without a name */
    u16 emflg;             /* 0x24: EM_FLAG of its members */
    u32 emId[5];           /* 0x28: their own numbers in the room */
    u8 itemTblNo[5];       /* 0x3C */
    u8 variant[5];         /* 0x41: cObj::variant */
    u32 umaEmId[5];        /* 0x48: emId of the horse */
    u8 field_0x5c[0xC];    /* 0x5C: not used */
};

/* The file itself, up to its first unit. */
struct EM_SET_DATA
{
    f32 plPos[3];          /* 0x00: where the player starts */
    f32 plAngle;           /* 0x0C */
    int unitNum;           /* 0x10 */
};

/* All groups of enemies and friends of a room, and the units (armies) they belong to. */
class cEmGroupInfo
{
public:
    enum EM_INFO_FLAG
    {
        EM_INFO_ACTIVE = 1,
        EM_INFO_DEAD = 2,
        EM_INFO_PL = 0x10,         /* one of the characters that the player can be too (cPl) */
        EM_INFO_BOSS = 0x40,       /* the leader of its unit */
        EM_INFO_NO_DEL = 0x80,     /* its model stays in memory */
        EM_INFO_GONE = 0x100,      /* dead, and no longer drawn */
        EM_INFO_NO_LAST_MSG = 0x200, /* nothing is said when this enemy is beaten */
        EM_INFO_NO_HIT = 0x400,    /* EMFLG_NO_HIT */
        EM_INFO_EVENT_WAIT = 0x800, /* EMFLG_EVENT_WAIT */
        EM_INFO_PANIC = 0x1000,    /* its men are already in panic because it was beaten */
        EM_INFO_NO_DIE_MSG = 0x2000, /* nothing is said when this friend is beaten */
        EM_INFO_4000 = 0x4000      /* on horses; nothing reads it */
    };
    enum KEY_FLAG /* the sign over the head of one that matters for the battle */
    {
        KEY_BUSYOU = 0x1, /* a commander; without it nothing is said when he is beaten */
        KEY_BOMB = 0x2,   /* the demolition man of r002 */
        KEY_GATE = 0x4,   /* those that come out of the gate of r000 */
        KEY_KIBA = 0x8,   /* the cavalry of r00b */
        KEY_ATAT = 0x10   /* the fortress of r007 */
    };
    /* One enemy or friend; it stays when its model is not in memory. */
    struct EM_INFO
    {
        VEC pos;               /* 0x00 */
        int id;                /* 0x10: eEmId */
        u16 flag;              /* 0x14: EM_INFO_FLAG */
        s16 nameId;            /* 0x16: -1 = a soldier without a name */
        u8 itemTblNo;          /* 0x18 */
        u8 field_0x19;         /* 0x19: padding */
        s16 basaraUpTime;      /* 0x1A */
        u8 field_0x1c;         /* 0x1C: not used */
        u8 variant;            /* 0x1D: cObj::variant */
        u8 spType;             /* 0x1E: for cEnemyHuman, the next one too */
        u8 firstSet;           /* 0x1F: its model has not been made yet */
        u8 unitBoss;           /* 0x20: the unit is beaten with it */
        u8 keyFlag;            /* 0x21: KEY_FLAG */
        u8 talkNo;             /* 0x22: which of its ten lines comes next */
        s8 atkTblNo;           /* 0x23: which list of attacks it uses */
        u8 talkCount;          /* 0x24: how often it has said all of them */
        u8 field_0x25[3];      /* 0x25: padding */
        int initHp;            /* 0x28 */
        int hp;                /* 0x2C */
        u32 emId;              /* 0x30: its own number in the room */
        f32 angle;             /* 0x34 */
        u32 umaEmId;           /* 0x38: emId of the horse it sits on, -1 = none */
        u32 offFrame;          /* 0x3C: when its model was taken away (cRoom::gameFrameCnt) */
        cEnemyHuman *em;       /* 0x40: NULL when it has no model */
    };
    enum UNIT_STATE
    {
        UNIT_WALK = 1,
        UNIT_ARRIVED = 2,
        UNIT_STOPPED = 3 /* cancelled or beaten */
    };
    enum UNIT_SIDE
    {
        SIDE_ENEMY = 0,
        SIDE_FRIEND = 1
    };
    enum UNIT_FLAG
    {
        UNIT_LORD = 1,     /* the lord of the enemies leads it */
        UNIT_DIE_TIMER = 2 /* from startUnitDieTimer(); dieTime runs only without it */
    };
    /* How a unit follows its way. */
    enum ROOT_KIND
    {
        ROOT_KEEP_WAY = 1, /* its members stay on the way even when they have a target */
        ROOT_LOOP = 2,   /* behind the last point it begins again */
        ROOT_NO_WARP = 4 /* a group that is far from its point stays where it is */
    };
    enum NAVI_DRAW /* units with a picture of their own on the map */
    {
        NAVI_DRAW_FRIEND = 1, /* one of the own side: the demolition man of r002 */
        NAVI_DRAW_GATE = 2,   /* three of the enemies: those that come out of the gate of r000, */
        NAVI_DRAW_KIBA = 4,   /* the cavalry of r00b */
        NAVI_DRAW_ATAT = 8    /* and the fortress of r007 */
    };
    enum NAVI_EFFECT
    {
        NAVI_EFFECT_BLINK = 0, /* until another one is set */
        NAVI_EFFECT_GENERATE = 1,
        NAVI_EFFECT_DELETE = 2,
        NAVI_EFFECT_SHORT = 5, /* blinks for three seconds */
        NAVI_EFFECT_NONE = 0xFF
    };
    enum
    {
        NAME_ID_LORD = 0,   /* nameId: the lord of the enemies */
        NAME_ID_MIKATA_1 = 24, /* two friends; who they are depends on the player (MikataBusyouIdTbl) */
        NAME_ID_MIKATA_2 = 25,
        UNIT_MAX = 50,
        NAME_MAX = 50,      /* the characters with a name (nameId) */
        GENE_HOZON_MAX = 200,
        CLIP_BLOCK_MAX = 25,
        MOVE_UNIT_MAX = 20,
        EM_NUM_MAX = 52,    /* so many have a model at once */
        GROUP_EM_MAX = 5,   /* the members of a group */
        KYOUKOU_BOTH = 2,
        BLOCK_NUM = 60      /* squares of the stage in one direction */
    };
    enum GROUP_STATE
    {
        GROUP_WAIT = 0,     /* the camera does not see it */
        GROUP_ACT_WAIT = 1, /* its models are being made */
        GROUP_ACT = 2,      /* its models are in memory */
        GROUP_DELETED = 3,  /* its models have just been taken away */
        GROUP_DIE = 4
    };
    struct EM_GROUP_INFO;
    /* A unit in the battle. */
    struct EM_UNIT_MOVE
    {
        VEC pos;               /* 0x00 */
        u8 rootState;          /* 0x10: UNIT_STATE */
        u8 naviDisp;           /* 0x11: it is on the map */
        u8 naviDispOld;        /* 0x12 */
        u8 field_0x13;         /* 0x13: only set to 1 */
        u16 flag;              /* 0x14: UNIT_FLAG */
        u8 bossDead;           /* 0x16 */
        u8 naviDraw;           /* 0x17: NAVI_DRAW */
        s16 timeOver;          /* 0x18: 1 = dieTime is over, its message is still to come; -1 = no */
        u8 field_0x1a[0x2];    /* 0x1A: not used */
        u8 naviEffect;         /* 0x1C: NAVI_EFFECT */
        u8 naviEffectOld;      /* 0x1D */
        u8 rootKind;           /* 0x1E: ROOT_KIND */
        u8 naviEffectIndex;    /* 0x1F */
        u32 naviEffectTime;    /* 0x20 */
        int kyoukouTime;       /* 0x24: so long it is in panic */
        f32 okRange;           /* 0x28: so near is at the goal */
        UNIT_ROOT_DATA root;   /* 0x2C: the way that it follows */
        _EM_UNIT_DATA data;    /* 0x38 */
        vector<EM_GROUP_INFO *> group; /* 0x84 */
    };
    enum GROUP_FLAG
    {
        GROUP_BEATEN = 1,
        GROUP_POS_FREE = 2,       /* each member has its own place */
        GROUP_IN_ACT = 4,         /* it is in the list actFirst */
        GROUP_IN_WAIT = 8,        /* the same for waitFirst; only taken away */
        GROUP_SET = 0x20,         /* its models were made once */
        GROUP_NO_DISP = 0x40,     /* it does not come up */
        GROUP_REMOVE = 0x80,      /* it goes out of the battle */
        GROUP_KEEP = 0x200,       /* its models stay; nothing sets it */
        GROUP_BATTLE_MSG = 0x400, /* its leader has spoken to the player */
        GROUP_LIFE_MSG = 0x800,   /* and again with a third of its life left */
        GROUP_LEFT = 0x2000,      /* is no longer needed in this battle */
        GROUP_FORCE = 0x4000,     /* it comes even when there are too many */
        GROUP_GENE = 0x8000       /* it comes from a place where groups are made */
    };
    struct EM_GROUP_INFO
    {
        VEC pos;               /* 0x00 */
        u8 infoNum;            /* 0x10 */
        u8 liveNum;            /* 0x11 */
        s8 leaderNo;           /* 0x12: which member leads it now */
        s8 state;              /* 0x13: GROUP_STATE */
        u8 groupId;            /* 0x14: which soldiers it has (Group_id_tbl) */
        u8 firstTalk;          /* 0x15: how many of the two first lines its leader has said */
        s8 timer;              /* 0x16: so long its models stay in any case */
        u8 field_0x17;         /* 0x17: padding */
        u16 flag;              /* 0x18: GROUP_FLAG */
        s16 formation;         /* 0x1A: EmGroupSetType */
        u32 emflg;             /* 0x1C: EM_FLAG of its members */
        u32 unitNo;            /* 0x20: -1 = no unit */
        int blockNo;           /* 0x24: the square it is in + 1, 0 = none */
        f32 angle;             /* 0x28 */
        f32 camDist;           /* 0x2C */
        EM_UNIT_MOVE *unit;    /* 0x30 */
        EM_GROUP_INFO *next;   /* 0x34 */
        EM_GROUP_INFO *prev;   /* 0x38 */
        u8 field_0x3c[0x4];    /* 0x3C: padding */
        VEC rootPos;           /* 0x40: where it goes next */
        u8 rootState;          /* 0x50: UNIT_STATE */
        u8 rootPosOn;          /* 0x51: it is on its way to rootPos */
        u16 rootPosNo;         /* 0x52: the point of the way */
        u16 rootWait;          /* 0x54: frames without a model until it may be set to its point */
        u8 field_0x56[0xA];    /* 0x56: padding */
        EM_INFO info[GROUP_EM_MAX]; /* 0x60: its members, the leader first */
    };

    /* A group from a place where groups are made, and which one it is. */
    struct GENE_HOZON
    {
        EM_GROUP_INFO *group; /* 0x00 */
        u32 emId;             /* 0x04 */
    };
    /* A square of the stage that is near the camera. */
    struct CLIP_BLOCK
    {
        f32 dist; /* 0x00 */
        int no;   /* 0x04 */
        int field_0x08; /* 0x08: not used */
    };
    /* A unit on its way. */
    struct MOVE_UNIT
    {
        u8 on;              /* 0x00 */
        EM_UNIT_MOVE *move; /* 0x04 */
    };

    void Initialize();
    void Release();
    void createUnitWork(u32 num);
    void freeUnitWork();
    int getBsyouLive(u32 no);
    void startUnitDieTimer(u32 unitNo);
    void stopUnitDieTimer(u32 unitNo);
    EM_GROUP_INFO *createGroupInfo();
    void createGroupInfoAll(u32 num);
    EM_UNIT_MOVE *setUnitWork(u32 unitNo, _EM_UNIT_DATA &data);
    void setNaviMapEffectIndex(u8 unitNo, u8 index);
    u8 getNaviMapEffectIndex(u8 unitNo);
    u8 getNaviMapEffect(u8 unitNo);
    u8 getNaviMapEffectOld(u8 unitNo);
    void setFever();
    int directGroupSet_Gene(EM_GROUP_INFO *group, SET_GENE_DATA *data);
    int directGroupSet_Pos(EM_GROUP_INFO *group, f32 *pos, s8 warp);
    int ckNameTekiBusyou(int nameId);
    void memCk();
    int ckSouDaiSyou(u32 unitNo);
    int ckBossLive(u32 unitNo);
    int defaultEnemyCk(u32 id, u32 side);
    int kyoukouEnemyCk(u32 id, u32 side);
    void chengeUnitTekiMikata(u32 unitNo);
    void groupRevival_infoPtr(EM_GROUP_INFO *group);
    void addUnit(EM_GROUP_INFO *group, u32 unitNo);
    void delUnit(EM_GROUP_INFO *group);
    void clrGeneHozon(int no);
    void move_wait();
    void move_act_wait();
    void evtEmWorkCreate_Unique_em_id(u32 emId);
    void evtEmWorkReset_Unique_em_id(u32 emId);
    void move_act();
    void enemyRndSet(u32 emId);
    int enemyGeneWarp(EM_GROUP_INFO *group);
    void enemyDraw(EM_INFO *info);
    void noDelDispOff(EM_INFO *info);
    void noDelDispOn(EM_INFO *info, f32 *pos, f32 *ang);
    void delAct(EM_GROUP_INFO *group);
    void gameWaitDel(EM_GROUP_INFO *group, u8 kind);
    int ckEmGroupInfo_act_wait(EM_GROUP_INFO *group, u32 num);
    void AddEmGroupInfo_act(EM_GROUP_INFO *group);
    void AddEmGroupInfo_act_wait(EM_GROUP_INFO *group);
    void AddEmGroupInfo_die(EM_GROUP_INFO *group);
    void DelEmGroupInfo_die(EM_GROUP_INFO *group);
    void DelEmGroupInfo_wait(EM_GROUP_INFO *group);
    void DelEmGroupInfo_act(EM_GROUP_INFO *group);
    void DelEmGroupInfo_act_wait(EM_GROUP_INFO *group);
    void Group_warp_Group(EM_GROUP_INFO *group, f32 *pos);
    int Set_MaviUnit(u32 unitNo, u8 on);
    int ckMikataBusyou(int nameId);
    int ckTekiBusyou(int nameId);
    void setArray(EM_GROUP_INFO *group, int blockNo);
    void delArray(EM_GROUP_INFO *group, int blockNo);
    EM_INFO *getEmGroup_Unique_em_id(u32 emId);
    EM_GROUP_INFO *getEmGroupInfo_Unique_em_id(u32 emId);
    int setGroup(SET_GENE_DATA *data, u32 emId);
    void allGameWaitDel();
    void unitNaviMatpMove();
    void set_EmInfo_KeyFlag(EM_INFO *info, u8 flag, u8 on);
    void set_EmInfo_KeyFlag_uniq(u32 emId, u8 flag, u8 on);
    void set_Die_Time(u32 unitNo, int time);
    void change_EmGroupInfoFlag(u32 unitNo, u32 flag);
    void set_NaviDraw_Unit(u32 unitNo, u8 flag, u8 on);
    void setKyoukouAll(s16 side, int time);
    void endKyoukouAll(s16 side);
    void send_Msg_Sp(u16 no, u16 nextNo);
    void send_Msg_So(u16 no);
    void setNaviMapEffect(u8 unitNo, u8 effect);
    void unitDispSet(u32 unitNo, u32 on);
    void unitNaviMapDispSet(u32 unitNo, u32 on, u8 effect);
    int getUnitPos_NaviMap(u32 unitNo, f32 *pos, u32 &side);
    void groupRevival(u32 emId);
    int setAtkTblNo(u32 emId, s8 tblNo);
    int set_NotCallMsg(u32 emId, u8 on);
    int get_old_NaviDisp(u32 unitNo);
    void Event_RootStart_uniq(u32 emId, u32 rootNo, u8 kind, f32 speed);
    void Event_RootStart_Unit(u32 unitNo, u32 rootNo, u8 kind, f32 speed);
    void Event_RootCancel_Unit(u32 unitNo);
    int get_UnitPos(u32 unitNo, f32 *pos);
    int is_Target_Pl(EM_INFO *info);
    int set_RootUnitArray(EM_UNIT_MOVE *unit);
    void Event_RootCancel_uniq(u32 emId);
    int check_RootTarget(EM_GROUP_INFO *group);
    void RootMove_ClipOut(EM_GROUP_INFO *group);
    void Check_TargetRng(EM_GROUP_INFO *group);
    void move_EvtRoot();
    void move_RootUnitArray();
    int get_EvtRootNearPoint(f32 *pos, UNIT_ROOT_DATA *root, u16 &no);
    int check_PointRange_Out(EM_GROUP_INFO *group, f32 range);
    int check_PointRange_In(EM_GROUP_INFO *group, f32 range);
    void check_NearPointRootData(EM_GROUP_INFO *group);
    void Set_GoalRoot_ClipOut(EM_GROUP_INFO *group);
    void Set_GoalRoot_ClipIn(EM_GROUP_INFO *group);
    int check_ClipIn(f32 *pos);
    int check_MoveArrayIn(f32 *pos);
    void Group_warp_uniq(u32 emId, f32 *pos);
    void Unit_warp_uniq(u32 emId, f32 *pos);
    int get_NaviDraw_Unit(u32 unitNo);
    void setKyoukouMituhide();
    void setKyoukou(u32 unitNo, int time);
    void endKyoukou(u32 unitNo);
    int getUnit_Teki_or_Mikata(u32 unitNo);
    void Unit_warp_Unit(u32 unitNo, f32 *pos);
    void setOkRange(u32 unitNo, f32 range);
    int Set_MaviWall(u32 no, u8 on, bool blink);
    int Set_MaviWall_Pos(u32 no, u8 on, f32 *pos, f32 angle, bool blink);
    int Set_MaviBlink(u32 unitNo, u8 on);
    int Set_MaviGoal(u32 no, f32 *pos, u8 on);

    cEmGroupInfo()
        : waitFirst(NULL), waitLast(NULL), actFirst(NULL), actLast(NULL), actWaitFirst(NULL), actWaitLast(NULL), unitWork(NULL)
    {
    }
    virtual ~cEmGroupInfo() {}

    int full;            /* 0x000: a group could not come, there are too many */
    int kyoukouTime;     /* 0x004: so long all of kyoukouSide are in panic */
    int kyoukouSide;     /* 0x008: UNIT_SIDE, or KYOUKOU_BOTH */
    cBlock<EM_GROUP_INFO> block; /* 0x00C: the groups that wait, by their place */
    cListCtrl<cEnemyHuman> stock[1]; /* 0x02C: soldiers without a group, to be used again */
    cListCtrl<cEmWep> stockWep; /* 0x03C: the same for weapons */
    u32 emWepNum;        /* 0x04C: weapons of enemies in memory, with those in stockWep */
    int gameStart;       /* 0x050 */
    MOVE_UNIT moveUnit[MOVE_UNIT_MAX]; /* 0x054 */
    GENE_HOZON geneHozon[GENE_HOZON_MAX]; /* 0x0F4 */
    int geneHozonNo;     /* 0x734: the next one to look at */
    CLIP_BLOCK clipBlock[CLIP_BLOCK_MAX]; /* 0x738: sorted by distance */
    int clipBlockNum;    /* 0x864 */
    int enemyRndSetOff;  /* 0x868: move_act does not call enemyRndSet from time to time */
    int groupNum;        /* 0x86C */
    int groupUseNum;     /* 0x870 */
    EM_GROUP_INFO *group; /* 0x874 */
    EM_GROUP_INFO *waitFirst; /* 0x878 */
    EM_GROUP_INFO *waitLast; /* 0x87C */
    EM_GROUP_INFO *actFirst; /* 0x880 */
    EM_GROUP_INFO *actLast; /* 0x884 */
    EM_GROUP_INFO *actWaitFirst; /* 0x888 */
    EM_GROUP_INFO *actWaitLast; /* 0x88C */
    EM_GROUP_INFO *dieFirst; /* 0x890 */
    EM_GROUP_INFO *dieLast; /* 0x894 */
    EM_UNIT_MOVE *unitWork; /* 0x898 */
    u8 field_0x89c[0x4]; /* 0x89C: padding */
    EM_UNIT_MOVE geneUnit; /* 0x8A0: of the groups that belong to no unit */
    u32 soldierMsgNo;    /* 0x940: 0 to 7: who speaks next when a leader is beaten (RoomBase::MSG_BOSS_DIE_ANSWER) */
    int emNum;           /* 0x944: how many have a model or will get one */
    int workId;          /* 0x948: the last cEnemy::workId given out */
    int unitNum;         /* 0x94C */
    u8 nameDead[NAME_MAX]; /* 0x950: who has been beaten, by nameId */
    u16 msgNo[4];        /* 0x982: which of three lines follows next time: MSG_FRIEND_HURRY, _DANGER, _DIE, _SAVED */
    int feverTime;       /* 0x98C */
    int feverWait;       /* 0x990: frames until the next sign of setFever() */
    int geneWarpTime;    /* 0x994: until enemyGeneWarp */
    /* 0x998: virtual table */
};

extern cEmGroupInfo *pEmGroupInfo;

/* A unit by its number; NULL before the units are created. */
static inline cEmGroupInfo::EM_UNIT_MOVE *get_UnitWork(cEmGroupInfo *info, u32 no)
{
    return info->unitWork ? &info->unitWork[no] : NULL;
}

#include "cEnemyHuman.h"

#endif
