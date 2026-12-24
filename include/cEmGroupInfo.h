#ifndef CEMGROUPINFO_H
#define CEMGROUPINFO_H

#include "cSetGene.h"
#include "types.h"
#include "vec.h"

class cEnemyHuman;

/* All groups of enemies and friends of a room, and the units (armies) they belong to. */
class cEmGroupInfo
{
public:
    enum EM_INFO_FLAG
    {
        EM_INFO_ACTIVE = 1,
        EM_INFO_DEAD = 2,
        EM_INFO_GONE = 0x100,      /* dead, and no longer drawn */
        EM_INFO_EVENT = 0x400,     /* GUESS: an event waits for it */
        EM_INFO_EVENT_WAIT = 0x800, /* GUESS */
        EM_INFO_NO_DIE_MSG = 0x2000 /* nothing is said when this friend is beaten */
    };
    /* One enemy or friend; it stays when its model is not in memory. */
    struct EM_INFO
    {
        VEC pos;               /* 0x00 */
        u8 field_0x10[4];
        u16 flag;              /* 0x14: EM_INFO_FLAG */
        s16 field_0x16;        /* 0x16 */
        u8 field_0x18[0xB];
        s8 atkTblNo;           /* 0x23: which list of attacks it uses */
        u8 field_0x24[4];
        int initHp;            /* 0x28 */
        int hp;                /* 0x2C */
        u32 emId;              /* 0x30: its own number in the room */
        u8 field_0x34[0xC];
        cEnemyHuman *em;       /* 0x40: NULL when it has no model */
    };
    enum UNIT_STATE
    {
        UNIT_WALK = 1,
        UNIT_ARRIVED = 2,
        UNIT_STOPPED = 3 /* GUESS */
    };
    enum GROUP_STATE
    {
        GROUP_ACT = 2, /* its models are in memory */
        GROUP_DIE = 4
    };
    struct EM_GROUP_INFO;
    struct UNIT_WORK
    {
        u8 field_0x00[0x10];
        u8 rootState;          /* 0x10: UNIT_STATE */
        u8 field_0x11;         /* 0x11 */
        u8 field_0x12[0xC];
        u8 flag;               /* 0x1E: bit 0: GUESS: its members look for a target in every block */
        u8 field_0x1f[0x1F];
        u16 groupNum;          /* 0x3E */
        u8 field_0x40[0x44];
        EM_GROUP_INFO **begin; /* 0x84 */
        EM_GROUP_INFO **end;   /* 0x88 */
        u8 field_0x8c[0x14];
    };
    enum GROUP_FLAG
    {
        GROUP_BEATEN = 1,
        GROUP_LEFT = 0x2000 /* GUESS: is no longer needed in this battle */
    };
    struct EM_GROUP_INFO
    {
        VEC pos;               /* 0x00 */
        u8 infoNum;            /* 0x10 */
        u8 field_0x11;
        u8 leaderNo;           /* 0x12: which member leads it now */
        s8 state;              /* 0x13: GROUP_STATE */
        u8 field_0x14[4];
        u16 flag;              /* 0x18: GROUP_FLAG */
        u8 field_0x1a[0xE];
        f32 angle;             /* 0x28 */
        u8 field_0x2c[4];
        UNIT_WORK *unit;       /* 0x30 */
        u8 field_0x34[0xC];
        VEC rootPos;           /* 0x40: where the unit goes next */
        u8 rootState;          /* 0x50: UNIT_STATE */
        u8 field_0x51[0xF];
        EM_INFO info[5];       /* 0x60: its members, the leader first */
    };

    int getBsyouLive(u32 no);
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
    void setKyoukouAll(s16 kind, int time);
    void endKyoukouAll(s16 kind);
    void send_Msg_Sp(u16 no, u16 speakerNo);
    void send_Msg_So(u16 no);
    void setNaviMapEffect(u8 unitNo, u8 effect);
    void unitDispSet(u32 unitNo, u32 on);
    void unitNaviMapDispSet(u32 unitNo, u32 on, u8 effect);
    int getUnitPos_NaviMap(u32 unitNo, f32 *pos, u32 &side);
    void groupRevival(u32 emId);
    int setAtkTblNo(u32 emId, s8 tblNo);
    int set_NotCallMsg(u32 emId, u8 on);
    int get_old_NaviDisp(u32 unitNo);
    void Event_RootStart_uniq(u32 emId, u32 rootNo, u8 kind, f32 range);
    void Event_RootStart_Unit(u32 unitNo, u32 rootNo, u8 kind, f32 range);
    void Event_RootCancel_Unit(u32 unitNo);
    void get_UnitPos(u32 unitNo, f32 *pos);
    int is_Target_Pl(EM_INFO *info);
    void Unit_warp_Unit(u32 unitNo, f32 *pos);
    void setOkRange(u32 unitNo, f32 range);
    int Set_MaviWall(u32 no, u8 on, bool blink);
    int Set_MaviWall_Pos(u32 no, u8 on, f32 *pos, f32 angle, bool blink);
    int Set_MaviBlink(u32 unitNo, u8 on);
    int Set_MaviGoal(u32 no, f32 *pos, u8 on);

    u8 field_0x000[0x50];
    int gameStart;       /* 0x050 */
    u8 field_0x054[0x814];
    int enemyRndSetOn;   /* 0x868: move_act calls enemyRndSet from time to time */
    u8 field_0x86c[0x2C];
    UNIT_WORK *unitWork; /* 0x898 */
    u8 field_0x89c[0x100];
};

extern cEmGroupInfo *pEmGroupInfo;

/* A unit by its number; NULL before the units are created. */
static inline cEmGroupInfo::UNIT_WORK *get_UnitWork(cEmGroupInfo *info, u32 no)
{
    return info->unitWork ? &info->unitWork[no] : NULL;
}

#include "cEnemyHuman.h"

#endif
