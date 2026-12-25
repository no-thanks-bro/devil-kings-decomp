/* The units and groups of a battle (class cEmGroupInfo): which groups get models because the camera sees them, spawn points, routes,
   defeated leaders, panic and the marks on the map. */
#include "cEmGroupInfo.h"

#include "caplib.h"
#include "cCamera.h"
#include "cEm35.h"
#include "cEmBase.h"
#include "cEmCtrl.h"
#include "cEmWep.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cObjLoad.h"
#include "cPlWep.h"
#include "cPl.h"
#include "cRoom.h"
#include "cScroll.h"
#include "cSndSE.h"
#include "em_sub.h"
#include "global.h"
#include "libc.h"
#include "main.h"
#include "RoomBase.h"
#include "sub_draw.h"
#include "YsClip.h"

#define SOURCE_FILE "D:/muhon/prog/cEmGroupInfo.cpp"

/* The numbers of the marks on the map: first the units, then the walls and the goals. */
enum
{
    MAP_NO_WALL = 100,
    MAP_NO_GOAL = 200
};

cEmGroupInfo *pEmGroupInfo;

f32 EmGroupSetType[4][5][2] = {
    { { 0.0f, 0.0f }, { 10.0f, 15.0f }, { -15.0f, 15.0f }, { 30.0f, 30.0f }, { -30.0f, 30.0f } },      /* a V with the leader at its tip */
    { { 0.0f, 0.0f }, { 15.0f, -15.0f }, { -15.0f, -15.0f }, { 30.0f, -30.0f }, { -30.0f, -30.0f } },  /* the same V, pointing the other way */
    { { 0.0f, 0.0f }, { 15.0f, 0.0f }, { -15.0f, 0.0f }, { 30.0f, 0.0f }, { -30.0f, 0.0f } },          /* a row */
    { { 0.0f, 0.0f }, { 8.0f, 8.0f }, { 8.0f, -8.0f }, { -8.0f, -8.0f }, { -8.0f, 8.0f } }             /* the men around the leader */
};

/* The distance between two points, without the height. */
f32 lengthXZ(f32 *a, f32 *b)
{
    VEC p;
    VEC q;

    copyVec(p, a);
    copyVec(q, b);
    p[1] = 0;
    q[1] = 0;
    return capVu0LengthAB(p, q);
}

void cEmGroupInfo::Initialize()
{
    waitFirst = NULL;
    waitLast = NULL;
    actFirst = NULL;
    actLast = NULL;
    actWaitFirst = NULL;
    actWaitLast = NULL;
    dieFirst = NULL;
    dieLast = NULL;
    emNum = 0;
    workId = 0;
    block.init(cMemory::HEAP_DEFAULT, BLOCK_LINE_NUM, BLOCK_LINE_NUM, BLOCK_SIZE);
    memset(&geneUnit, 0, sizeof(geneUnit));
    for (int i = 0; i < NAME_MAX; i++)
        nameDead[i] = 0;
    feverTime = 0;
    feverWait = 0;
    for (int i = 0; i < MOVE_UNIT_MAX; i++) {
        moveUnit[i].on = 0;
        moveUnit[i].move = NULL;
    }
    for (u32 i = 0; i < 1; i++)
        stock[i].clear();
    stockWep.clear();
    emWepNum = 0;
    groupUseNum = 0;
    groupNum = 0;
    group = NULL;
    soldierMsgNo = GameRnd() & 7;
    geneWarpTime = 0;
    enemyRndSetOff = 0;
    kyoukouTime = 0;
    geneHozonNo = 0;
    for (int i = 0; i < GENE_HOZON_MAX; i++) {
        geneHozon[i].group = NULL;
        geneHozon[i].emId = -1;
    }
    gameStart = 1;
    msgNo[0] = Sys.frame % 3;
    msgNo[1] = Sys.frame % 3;
    msgNo[2] = Sys.frame % 3;
    msgNo[3] = Sys.frame % 3;
}

void cEmGroupInfo::Release()
{
    if (unitWork) {
        for (u32 i = 0; i < UNIT_MAX; i++) {
            if (unitWork[i].data.side == SIDE_FRIEND && unitWork[i].naviDisp == 1)
                EmCtrl.friendNaviNum++;
        }
    }
    if (group) {
        Memory.set_heapKindCheckFlag(0);
        delete[] group;
    }
    group = NULL;
    block.release();
    freeUnitWork();
    geneHozonNo = 0;
    for (int i = 0; i < GENE_HOZON_MAX; i++) {
        geneHozon[i].group = NULL;
        geneHozon[i].emId = -1;
    }
}

void cEmGroupInfo::createUnitWork(u32 num)
{
    if (num) {
        unitWork = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 319) EM_UNIT_MOVE[num];
        unitNum = num;
    }
}

void cEmGroupInfo::freeUnitWork()
{
    if (unitWork) {
        Memory.set_heapKindCheckFlag(0);
        delete[] unitWork;
    }
}

/* 1 = the character with this name is defeated, in spite of the name of the function. */
int cEmGroupInfo::getBsyouLive(u32 no)
{
    return nameDead[no];
}

/* A slip: unitWork[unitNo] is missing, here and in stopUnitDieTimer(), so the flag is always that of the first unit. */
void cEmGroupInfo::startUnitDieTimer(u32 unitNo)
{
    unitWork->flag |= UNIT_DIE_TIMER;
}

void cEmGroupInfo::stopUnitDieTimer(u32 unitNo)
{
    unitWork->flag &= ~UNIT_DIE_TIMER;
}

/* Takes the next unused group from those that createGroupInfoAll() has made. */
cEmGroupInfo::EM_GROUP_INFO *cEmGroupInfo::createGroupInfo()
{
    EM_GROUP_INFO *p = &group[groupUseNum];

    groupUseNum++;
    p->state = GROUP_WAIT;
    return p;
}

void cEmGroupInfo::createGroupInfoAll(u32 num)
{
    group = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 376) EM_GROUP_INFO[num];
    memset(group, 0, sizeof(EM_GROUP_INFO) * num);
}

cEmGroupInfo::EM_UNIT_MOVE *cEmGroupInfo::setUnitWork(u32 unitNo, _EM_UNIT_DATA &data)
{
    unitWork[unitNo].data = data;
    if (unitWork[unitNo].data.dieTime == 0)
        unitWork[unitNo].data.dieTime = -1;
    else
        unitWork[unitNo].data.dieTime = unitWork[unitNo].data.dieTime * 60;
    unitWork[unitNo].rootState = 0;
    unitWork[unitNo].field_0x13 = 1;
    unitWork[unitNo].kyoukouTime = 0;
    unitWork[unitNo].okRange = 15.0f;
    unitWork[unitNo].group.reserve(20);
    unitWork[unitNo].timeOver = -1;
    unitWork[unitNo].naviEffectOld = NAVI_EFFECT_NONE;
    unitWork[unitNo].naviEffect = NAVI_EFFECT_NONE;
    unitWork[unitNo].naviEffectIndex = 0xFF;
    unitWork[unitNo].naviEffectTime = 0;
    return &unitWork[unitNo];
}

/* Sets how a unit is marked on the map. */
void cEmGroupInfo::setNaviMapEffect(u8 unitNo, u8 effect)
{
    EM_UNIT_MOVE *unit = get_UnitWork(this, unitNo); /* not used */

    switch (effect) {
    case NAVI_EFFECT_SHORT:
        unitWork[unitNo].naviEffect = NAVI_EFFECT_BLINK;
        unitWork[unitNo].naviEffectTime = 180;
        break;
    case NAVI_EFFECT_BLINK:
        unitWork[unitNo].naviEffect = NAVI_EFFECT_BLINK;
        unitWork[unitNo].naviEffectTime = 0xFFFFFFFF;
        break;
    case NAVI_EFFECT_GENERATE:
    case NAVI_EFFECT_DELETE:
        unitWork[unitNo].naviEffect = effect;
        unitWork[unitNo].naviEffectTime = 1;
        break;
    default:
        unitWork[unitNo].naviEffect = effect;
        unitWork[unitNo].naviEffectTime = 0;
        break;
    }
}

void cEmGroupInfo::setNaviMapEffectIndex(u8 unitNo, u8 index)
{
    unitWork[unitNo].naviEffectIndex = index;
}

u8 cEmGroupInfo::getNaviMapEffectIndex(u8 unitNo)
{
    return unitWork[unitNo].naviEffectIndex;
}

u8 cEmGroupInfo::getNaviMapEffect(u8 unitNo)
{
    return unitWork[unitNo].naviEffect;
}

u8 cEmGroupInfo::getNaviMapEffectOld(u8 unitNo)
{
    return unitWork[unitNo].naviEffectOld;
}

/* An allied leader has fallen or his unit's time has run out: ten times, once per second, the enemy generals order
   their men to attack (move_EvtRoot). */
void cEmGroupInfo::setFever()
{
    SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_SIGN, 0);
    feverTime = 10;
    feverWait = 0;
}

void cEmGroupInfo::unitDispSet(u32 unitNo, u32 on)
{
    if (unitNo != -1) {
        for (EM_GROUP_INFO **it = unitWork[unitNo].group.begin(); it != unitWork[unitNo].group.end(); it++) {
            if (on == 1)
                (*it)->flag &= ~GROUP_NO_DISP;
            if (on == 0)
                (*it)->flag |= GROUP_NO_DISP;
        }
    }
}

void cEmGroupInfo::unitNaviMapDispSet(u32 unitNo, u32 on, u8 effect)
{
    if (unitNo != -1) {
        if (on == 1 && unitWork[unitNo].bossDead == 0) {
            unitWork[unitNo].naviDisp = 1;
            if (effect == 1)
                Set_MaviUnit(unitNo, 1);
        }
        if (on == 0) {
            if (effect == 1)
                Set_MaviUnit(unitNo, 0);
            unitWork[unitNo].naviDisp = 0;
        }
    }
}

int cEmGroupInfo::setAtkTblNo(u32 emId, s8 tblNo)
{
    EM_INFO *info = getEmGroup_Unique_em_id(emId);

    info->atkTblNo = tblNo;
    if (info->em && (info->flag & EM_INFO_PL)) {
        cPl *pl = (cPl *)info->em;

        pl->setEmPlAtkTblNo(tblNo);
    }
    return 0;
}

cEmGroupInfo::EM_INFO *cEmGroupInfo::getEmGroup_Unique_em_id(u32 emId)
{
    for (int i = 0; i < groupNum; i++) {
        EM_GROUP_INFO *p = &group[i];

        for (int j = 0; j < p->infoNum; j++) {
            if (p->info[j].emId == emId)
                return &p->info[j];
        }
    }
    return NULL;
}

cEmGroupInfo::EM_GROUP_INFO *cEmGroupInfo::getEmGroupInfo_Unique_em_id(u32 emId)
{
    for (int i = 0; i < groupNum; i++) {
        EM_GROUP_INFO *p = &group[i];

        for (int j = 0; j < p->infoNum; j++) {
            if (p->info[j].emId == emId)
                return p;
        }
    }
    return NULL;
}

static inline GROUP_ID_TBL *getGroupIdTbl(int no)
{
    return &Group_id_tbl[no];
}

/* Makes a group of soldiers at a spawn point. emId: the leader that it belongs to. Returns 0, or -1 if there is no room. */
int cEmGroupInfo::setGroup(SET_GENE_DATA *data, u32 emId)
{
    EM_GROUP_INFO *p = dieFirst;
    VEC camPos;
    int i;

    if (!p)
        return -1;
    if (emNum + getGroupIdTbl(data->groupId)->emNum > EM_NUM_MAX) {
        full = 1;
        return -1;
    }
    emNum += getGroupIdTbl(data->groupId)->emNum;
    p->liveNum = getGroupIdTbl(data->groupId)->emNum;
    p->infoNum = getGroupIdTbl(data->groupId)->emNum;
    p->emflg = 0;
    p->groupId = data->groupId;
    for (i = 0; i < p->infoNum; i++) {
        int setId = EmCtrl.getEmSetEmId(-1, data->groupId, SIDE_ENEMY, i);

        p->info[i].id = EmCtrl.getEmId(setId, 0);
        p->emflg |= EMFLG_ENEMY;
        p->info[i].emId = -1;
        p->info[i].nameId = -1;
        p->info[i].itemTblNo = 0;
        p->info[i].flag = 0;
        p->info[i].spType = 0;
        p->info[i].basaraUpTime = 0;
        p->info[i].initHp = EmCtrl.retLife(setId);
        p->info[i].hp = EmCtrl.retLife(setId);
        p->info[i].offFrame = 0;
    }
    p->unit = &geneUnit;
    p->unitNo = -1;
    p->flag = GROUP_GENE;
    p->formation = 0;
    p->pos[0] = data->x;
    p->pos[1] = 0;
    p->pos[2] = data->z;
    p->pos[3] = 1.0f;
    p->pos[1] = GetPosY(p->pos, ATARI_GROUND);
    p->leaderNo = 0;
    copyVec(camPos, CamWork.get_pos());
    p->angle = Muki_plus_y(p->pos, camPos, 0, PI);
    DelEmGroupInfo_die(p);
    AddEmGroupInfo_act_wait(p);
    int no;
    for (no = 0; no < GENE_HOZON_MAX; no++) {
        if (!geneHozon[no].group) {
            geneHozon[no].group = p;
            geneHozon[no].emId = emId;
            break;
        }
    }
    if (no == GENE_HOZON_MAX)
        p->flag |= GROUP_REMOVE;
    return 0;
}

int cEmGroupInfo::directGroupSet_Gene(EM_GROUP_INFO *p, SET_GENE_DATA *data)
{
    gameWaitDel(p, 0);
    if (p->state != GROUP_DELETED)
        return 0;
    p->pos[0] = data->x;
    p->pos[1] = 0;
    p->pos[2] = data->z;
    p->pos[3] = 1.0f;
    p->pos[1] = GetPosY(p->pos, ATARI_GROUND);
    int blockNo = EmCtrl.getBlockNo(p->pos);
    pEmGroupInfo->block.add(p, blockNo);
    p->state = GROUP_WAIT;
    p->blockNo = blockNo + 1;
    return 0;
}

/* Puts a group without models into the grid cell of pos. warp: if there is no ground at pos, the group moves to the next point
   of its route. */
int cEmGroupInfo::directGroupSet_Pos(EM_GROUP_INFO *p, f32 *pos, s8 warp)
{
    copyVec(p->pos, pos);
    f32 y = GetPosY(p->pos, ATARI_GROUND);
    p->pos[1] = y;
    if (y == POS_Y_NONE) {
        if (warp == 1)
            Group_warp_Group(p, p->rootPos);
    } else {
        gameWaitDel(p, 0);
    }
    if (p->state != GROUP_DELETED)
        return 0;
    int blockNo = EmCtrl.getBlockNo(p->pos);

    setArray(p, blockNo);
    p->blockNo = blockNo + 1;
    p->state = GROUP_WAIT;
    for (int i = 0; i < p->infoNum; i++) {
        if ((p->info[i].flag & EM_INFO_NO_DEL) && p->info[i].em) {
            if (p->info[i].em->uma) {
                copyVec(p->info[i].em->uma->pos, p->pos);
                copyVec(p->info[i].em->uma->oldPos, p->pos);
                p->info[i].em->uma->PartsInit();
                p->info[i].em->pos[0] = 0;
                p->info[i].em->pos[1] = 1.5f;
                p->info[i].em->pos[2] = 1.0f;
                p->info[i].em->pos[3] = 1.0f;
                p->info[i].em->PartsInit();
                copyVec(p->info[i].em->pos, p->pos);
                copyVec(p->info[i].em->oldPos, p->pos);
            } else {
                copyVec(p->info[i].em->pos, p->pos);
                copyVec(p->info[i].em->oldPos, p->pos);
                p->info[i].em->PartsInit();
            }
        }
    }
    return 0;
}

int cEmGroupInfo::getUnitPos_NaviMap(u32 unitNo, f32 *pos, u32 &side)
{
    EM_UNIT_MOVE *work;

    if (!unitWork || unitNo == -1)
        return 0;
    work = &unitWork[unitNo];
    if (!work->naviDisp)
        return 0;
    copyVec(pos, work->pos);
    side = work->data.side;
    return 1;
}

/* Whether the ruler of the enemies leads the unit. */
int cEmGroupInfo::ckSouDaiSyou(u32 unitNo)
{
    if (!unitWork)
        return 0;
    if (unitNo == -1)
        return 0;
    return unitWork[unitNo].flag & UNIT_LORD;
}

int cEmGroupInfo::ckBossLive(u32 unitNo)
{
    return unitWork[unitNo].bossDead == 0;
}

/* Whether soldiers of this kind can change sides (chengeUnitTekiMikata). */
int cEmGroupInfo::defaultEnemyCk(u32 id, u32 side)
{
    if (side && id == EM_TYPE_SHINOBI)
        return 1;
    switch (id) {
    case EM_TYPE_SWORD:
    case EM_TYPE_SPEAR:
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
    case EM_TYPE_TEPPOU:
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_14:
    case EM_TYPE_BUSYOU_15:
        return 1;
    }
    return 0;
}

/* Whether this kind of soldier can panic. */
int cEmGroupInfo::kyoukouEnemyCk(u32 id, u32 side)
{
    if (EmCtrl.ck_DemonArmy(side) == 1)
        return 0;
    if (side == SIDE_ENEMY)
        Game.get_pRoom();
    else
        Game.get_pRoom();
    switch (id) {
    case EM_TYPE_TEPPOU:
    case EM_TYPE_SHINOBI:
        return 1;
    case EM_TYPE_SWORD:
    case EM_TYPE_SPEAR:
    case EM_TYPE_YUMI:
        return 1;
    }
    return 0;
}

/* The unit changes sides. A group leaves the battle instead if it has a soldier with a name, one of a kind that cannot
   change sides or one whose model for the new side is not in memory. */
void cEmGroupInfo::chengeUnitTekiMikata(u32 unitNo)
{
    if (unitNo != -1) {
        _EM_UNIT_DATA *data = &unitWork[unitNo].data;

        if (data) {
            int bossOn = 0;

            for (EM_GROUP_INFO **it = unitWork[unitNo].group.begin(); it != unitWork[unitNo].group.end(); it++) {
                EM_GROUP_INFO *p = *it;
                int ok = 1;
                u32 i;

                for (i = 0; i < p->infoNum; i++) {
                    if (p->info[i].nameId != -1) {
                        ok = 0;
                        break;
                    }
                    if (!defaultEnemyCk(EmCtrl.getEmSetEmId(p->info[i].nameId, p->groupId, data->side == SIDE_ENEMY, i), 0))
                        ok = 0;
                    if (!ok)
                        break;
                    int id = EmCtrl.getEmId(EmCtrl.getEmSetEmId(p->info[i].nameId, p->groupId, data->side == SIDE_ENEMY, i), data->side == SIDE_ENEMY);
                    if (!EmCtrl.ckCopyMotoWork((eEmId)id)) {
                        ok = 0;
                        break;
                    }
                    u32 no = id - EM_ID_ZAKO_TOP;
                    if (!ObjLoad.ckMdbLoad(Em_load_data_tbl[no / EM_ID_ZAKO_NUM][no % EM_ID_ZAKO_NUM].mdbNo)) {
                        ok = 0;
                        break;
                    }
                }
                if (ok == 1) {
                    for (i = 0; i < p->infoNum; i++) {
                        if (data->side == SIDE_ENEMY) {
                            int setId = EmCtrl.getEmSetEmId(p->info[i].nameId, p->groupId, data->side == SIDE_ENEMY, i);
                            p->info[i].id = EmCtrl.getEmId(setId, data->side == SIDE_ENEMY);
                            p->emflg |= EMFLG_FRIEND;
                            p->emflg &= ~EMFLG_ENEMY;
                        } else {
                            int setId = EmCtrl.getEmSetEmId(p->info[i].nameId, p->groupId, data->side == SIDE_ENEMY, i);
                            p->info[i].id = EmCtrl.getEmId(setId, data->side == SIDE_ENEMY);
                            p->emflg |= EMFLG_ENEMY;
                            p->emflg &= ~EMFLG_FRIEND;
                        }
                        p->info[i].itemTblNo = 0;
                        p->info[i].flag &= ~EM_INFO_BOSS;
                        if (bossOn == 0) {
                            bossOn = 1;
                            p->info[i].flag |= EM_INFO_BOSS;
                            unitWork[p->unitNo].naviDisp = 1;
                            copyVec(p->unit->pos, p->pos);
                        }
                    }
                    groupRevival_infoPtr(p);
                } else {
                    p->flag |= GROUP_REMOVE;
                }
            }
            data->side = data->side == SIDE_ENEMY;
            unitWork[unitNo].bossDead = 0;
        }
    }
}

void cEmGroupInfo::groupRevival(u32 emId)
{
    groupRevival_infoPtr(pEmGroupInfo->getEmGroupInfo_Unique_em_id(emId));
}

void cEmGroupInfo::groupRevival_infoPtr(EM_GROUP_INFO *p)
{
    if (p) {
        p->flag &= ~GROUP_BEATEN;
        for (int i = 0; i < p->infoNum; i++) {
            p->info[i].flag &= ~(EM_INFO_DEAD | EM_INFO_GONE);
            p->info[i].hp = p->info[i].initHp;
            p->leaderNo = 0;
            if (p->info[i].flag & EM_INFO_PL)
                ((cPl *)p->info[i].em)->plRevival();
            if (p->info[i].nameId != -1)
                nameDead[p->info[i].nameId] = 0;
            if (p->info[i].unitBoss) {
                p->info[i].flag |= EM_INFO_BOSS;
                unitWork[p->unitNo].bossDead = 0;
                unitNaviMapDispSet(p->unitNo, 1, 1);
            }
        }
    }
}

void cEmGroupInfo::addUnit(EM_GROUP_INFO *p, u32 unitNo)
{
    if (p->unit)
        delUnit(p);
    p->unit = &unitWork[unitNo];
    p->unit->group.push_back(p);
    p->unitNo = unitNo;
}

void cEmGroupInfo::delUnit(EM_GROUP_INFO *p)
{
    if (p->unitNo != -1) {
        p->unit->group.push_back(p);
        for (EM_GROUP_INFO **it = p->unit->group.begin(); it != p->unit->group.end(); it++) {
            if (*it == p) {
                p->unit->group.erase(it);
                break;
            }
        }
    }
}

/* A group from a spawn point leaves the battle. no: its index in geneHozon. */
void cEmGroupInfo::clrGeneHozon(int no)
{
    EM_GROUP_INFO *p = geneHozon[no].group;

    if (p) {
        geneHozon[no].group = NULL;
        geneHozon[no].emId = -1;
        delArray(p, p->blockNo - 1);
        p->blockNo = 0;
        AddEmGroupInfo_die(p);
        p->flag &= ~GROUP_REMOVE;
    }
}

/* Whether two cells of the grid are more than two cells apart. */
static inline int blockFarCk(int a, int b)
{
    int ax = a % BLOCK_LINE_NUM;
    int az = a / BLOCK_LINE_NUM;
    int bx = b % BLOCK_LINE_NUM;
    int bz = b / BLOCK_LINE_NUM;
    int far = 0;

    if (bx < ax - 2)
        far = 1;
    if (ax + 2 < bx)
        far = 1;
    if (bz < az - 2)
        far = 1;
    if (az + 2 < bz)
        far = 1;
    return far;
}

/* Moves the groups that the camera sees from the cells of the grid to the list of groups that get models. */
void cEmGroupInfo::move_wait()
{
    VEC pos;
    EM_GROUP_INFO *p;
    int no;

    if (Game.get_pRoom()->startEvtFlag == 1)
        gameStart = 1;
    full = 0;
    copyVec(pos, CamWork.get_pos());
    int x = (int)(pos[0] / BLOCK_SIZE);
    int z = (int)(pos[2] / BLOCK_SIZE);
    int blockNo = EmCtrl.getBlockNo(pos);
    clipBlockNum = 0;
    /* clipBlock has room for only CLIP_BLOCK_MAX of them; nothing checks this. */
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        no = g_rScr->GetDrawBlockIndexByIndex(i, x, z);
        if (no > -1) {
            VEC center;
            int bx = no % BLOCK_LINE_NUM;
            int bz = no / BLOCK_LINE_NUM;

            center[0] = bx * BLOCK_SIZE + BLOCK_SIZE / 2;
            center[1] = pos[1];
            center[2] = bz * BLOCK_SIZE + BLOCK_SIZE / 2;
            if (blockNo == no) {
                clipBlock[clipBlockNum].dist = lengthXZ(center, pos);
                clipBlock[clipBlockNum].no = no;
                clipBlockNum++;
            } else if (CamWork.CheckViewVolumeXZEm(center, 40.0f, 0) == 1) {
                clipBlock[clipBlockNum].dist = lengthXZ(center, pos);
                clipBlock[clipBlockNum].no = no;
                clipBlockNum++;
            }
        }
    }
    for (int i = 0; i < clipBlockNum; i++) {
        /* the nearest first; a slip: counts i instead of j, so only cell 1 is compared with the others */
        for (int j = i + 1; i < clipBlockNum; i++) {
            if (clipBlock[i].dist > clipBlock[j].dist) {
                CLIP_BLOCK tmp = clipBlock[i];

                clipBlock[i] = clipBlock[j];
                clipBlock[j] = tmp;
            }
        }
    }
    if (geneHozon[geneHozonNo].group) {
        p = geneHozon[geneHozonNo].group;
        if (p->state == GROUP_WAIT) {
            if (blockFarCk(blockNo, p->blockNo - 1) == 1)
                clrGeneHozon(geneHozonNo);
        }
    }
    geneHozonNo++;
    if (geneHozonNo >= GENE_HOZON_MAX)
        geneHozonNo = 0;
    for (int i = 0; i < clipBlockNum; i++) {
        EM_GROUP_INFO *next;

        no = clipBlock[i].no;
        p = block.first[no];
        while (p) {
            u8 force = 0;

            next = p->next;
            if (p->flag & GROUP_NO_DISP) {
                p = next;
                continue;
            }
            if (p->flag & GROUP_LEFT) {
                p->flag &= ~GROUP_LEFT;
                p = next;
                continue;
            }
            if (p->flag & GROUP_BEATEN) {
                p = next;
                continue;
            }
            if (p->flag & GROUP_REMOVE) {
                delArray(p, p->blockNo - 1);
                p->blockNo = 0;
                AddEmGroupInfo_die(p);
                p->flag &= ~GROUP_REMOVE;
                p = next;
                continue;
            }
            p->liveNum = 0;
            for (int j = 0; j < p->infoNum; j++) {
                if (!(p->info[j].flag & EM_INFO_DEAD))
                    p->liveNum++;
            }
            if (p->liveNum == 0) {
                p = next;
                continue;
            }
            if (!(p->flag & GROUP_FORCE)) {
                if (emNum + p->liveNum > EM_NUM_MAX) {
                    p = next;
                    continue;
                }
            } else {
                force = 1;
            }
            f32 rate = 0;
            if (CamWork.CheckViewVolumeXZEm(p->pos, 1.0f, force) == 1)
                rate = 1.0f;
            if (rate == 0) {
                p = next;
                continue;
            }
            if (emNum + p->liveNum > EM_NUM_MAX && ckEmGroupInfo_act_wait(p, p->liveNum)) {
                full = 1;
                return;
            }
            emNum += p->liveNum;
            p->timer = 120;
            delArray(p, p->blockNo - 1);
            p->blockNo = 0;
            AddEmGroupInfo_act_wait(p);
            if (gameStart == 0) /* during the battle only one group per frame */
                return;
            p = next;
        }
    }
}

/* The cell of the grid that pos is in. */
static inline int getPosBlockNo(f32 *pos, f32 blockSize)
{
    return (int)(pos[2] / blockSize) * BLOCK_LINE_NUM + (int)(pos[0] / blockSize);
}

/* Makes the models of the groups that move_wait() has put into its list: one enemy per frame, but all at once when the
   battle starts. A group that is complete goes into the list of move_act(). */
void cEmGroupInfo::move_act_wait()
{
    VEC rotOfs;
    VEC pos;
    VEC ofs;
    VEC ang;
    MTX mat;
    VEC start;
    VEC end;
    u32 hit;
    EM_GROUP_INFO *next;

    if (!actWaitFirst)
        return;
    EM_GROUP_INFO *p = actWaitFirst;
    /* the loop over the groups; it comes back here from the end of the function */
nextGroup:
    next = p->next;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, p->angle);
    for (u32 i = 0; i < p->infoNum; i++) {
        if (!(p->info[i].flag & EM_INFO_ACTIVE) && !(p->info[i].flag & EM_INFO_DEAD)) {
            cEnemyHuman *em;

            ofs[0] = EmGroupSetType[p->formation][i][0];
            ofs[1] = 0;
            ofs[2] = EmGroupSetType[p->formation][i][1];
            ofs[3] = 1.0f;
            if (!(p->flag & GROUP_POS_FREE)) {
                ang[0] = 0;
                ang[1] = p->angle;
                ang[2] = 0;
                ang[3] = 1.0f;
                sceVu0ApplyMatrix(rotOfs, mat[0], ofs);
                pos[0] = p->pos[0] + rotOfs[0];
                pos[1] = p->pos[1];
                pos[2] = p->pos[2] + rotOfs[2];
                pos[3] = 1.0f;
                copyVec(start, p->pos);
                copyVec(end, pos);
                start[1] += 10.0f;
                end[1] += 10.0f;
                cAD.HitCheck(hit, start, end, ATARI_WALL, 0, 0, NULL, NULL);
                /* behind a wall: at the position of the group instead */
                if (hit)
                    copyVec(pos, p->pos);
            } else {
                copyVec(pos, p->info[i].pos);
                ang[0] = 0;
                ang[1] = p->info[i].angle;
                ang[2] = 0;
                ang[3] = 1.0f;
                if (GetPosY(pos, ATARI_GROUND) == POS_Y_NONE)
                    copyVec(pos, p->pos);
            }
            if (p->info[i].flag & EM_INFO_NO_DEL) {
                if (p->info[i].flag & EM_INFO_PL) {
                    noDelDispOn(&p->info[i], pos, ang);
                    cPl *pl = (cPl *)p->info[i].em;
                    pl->Initialize();
                    pl->ShowSignal();
                    for (int j = 0; j < cPl::WEP_MAX; j++) {
                        cPlWep *wep = pl->plWep[j];

                        if (wep) {
                            wep->Initialize();
                            wep->PartsInit();
                        }
                    }
                } else {
                    noDelDispOn(&p->info[i], pos, ang);
                }
                em = p->info[i].em;
                copyVec(p->unit->pos, em->getWorldPos());
                workId++;
                if (workId >= EM_NUM_MAX)
                    workId = 0;
                em->setWorkId(workId);
            } else {
                if (EmCtrl.getEmWorkType((eEmId)p->info[i].id) == 0) {
                    em = stock[0].getLast();
                    if (!em) {
                        if (!Memory.getHeapRest(cMemory::HEAP_ENEMY))
                            return;
                        if (EmCtrl.ckPartsWorkNum(16))
                            return;
                        em = (cEnemyHuman *)EmCtrl.CreateEm((eEmId)p->info[i].id, 0);
                    } else {
                        stock[0].del(em);
                        EmCtrl.CopyEm_Zako((eEmId)p->info[i].id, em);
                    }
                } else {
                    switch (p->info[i].id) {
                    case ARMY_EM_ID(ARMY_ODA, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_UESUGI, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_TAKEDA, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_DATE, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_TOKUGAWA, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_HOUJO, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_ITSUKI, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_XAVIER, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_CHOSOGABE, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_AKECHI, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_MOURI, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_SHIMADSU, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_IMAGAWA, EM_TYPE_KIBA):
                    case ARMY_EM_ID(ARMY_MAEDA, EM_TYPE_KIBA):
                        if (EmCtrl.ckPartsWorkNum(27))
                            return;
                        break;
                    default:
                        if (EmCtrl.ckPartsWorkNum(2))
                            return;
                        break;
                    }
                    if (Memory.getHeapRest(cMemory::HEAP_ENEMY)) {
                        em = (cEnemyHuman *)EmCtrl.CreateEm((eEmId)p->info[i].id, 0);
                    } else {
                        em = stock[0].getLast();
                        if (!em)
                            return;
                        stock[0].del(em);
                        Memory.set_heapKindCheckFlag(1);
                        Memory.freeHeapKindCheck(em, cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 1820);
                        Memory.set_heapKindCheckFlag(0);
                        delete em;
                        em = (cEnemyHuman *)EmCtrl.CreateEm((eEmId)p->info[i].id, 0);
                    }
                }
                copyVec(em->pos, pos);
                copyVec(em->oldPos, pos);
                copyVec(em->ang, ang);
                workId++;
                if (workId >= EM_NUM_MAX)
                    workId = 0;
                em->setWorkId(workId);
                em->Initialize();
            }
            if (!(p->flag & GROUP_SET))
                p->flag |= GROUP_SET;
            if (p->info[i].firstSet == 1) {
                em->firstSet = 1;
                p->info[i].firstSet = 0;
            } else {
                em->firstSet = 0;
            }
            copyVec(em->groupOfs, ofs);
            if (!(p->flag & GROUP_POS_FREE)) {
                copyVec(em->basePos, em->pos);
                em->basePos[3] = 1.0f;
                em->baseBlockNo = EmCtrl.getBlockNo(p->pos);
            } else {
                copyVec(em->basePos, p->pos);
                em->basePos[3] = 1.0f;
                em->baseBlockNo = EmCtrl.getBlockNo(p->pos);
            }
            if (p->info[i].flag & EM_INFO_NO_HIT)
                *em->getEmflg() |= EMFLG_NO_HIT;
            if (p->info[i].flag & EM_INFO_EVENT_WAIT)
                *em->getEmflg() |= EMFLG_EVENT_WAIT;
            if (p->flag & GROUP_GENE)
                *em->getEmBaseFlg() |= EMBASEFLG_GENE;
            em->uniqueId = p->info[i].emId;
            em->set_Group(p);
            em->allClearGroupMemberPtr();
            if (p->leaderNo == i)
                em->setGroupManagerPtr_2(NULL);
            else
                em->setGroupManagerPtr_2(p->info[p->leaderNo].em);
            if (gameStart)
                em->SetAlpha(0x40);
            else
                em->SetAlpha(1);
            em->setItemTblNo(p->info[i].itemTblNo);
            em->setNameId(p->info[i].nameId);
            em->variant = p->info[i].variant;
            em->spType = p->info[i].spType;
            /* a slip: offFrame was taken from gameFrameCnt, not from gameTimerCnt */
            if (p->info[i].offFrame + 180 > Game.get_pRoom()->get_gameTimerCnt()) {
                em->settBasaraUpTime(p->info[i].basaraUpTime);
            } else {
                p->info[i].basaraUpTime = 0;
                em->settBasaraUpTime(0);
            }
            p->info[i].em = em;
            p->info[i].offFrame = 0;
            em->setHp(p->info[i].initHp);
            p->info[i].em->setHpNoInit(p->info[i].hp);
            *p->info[i].em->getEmflg() |= p->emflg;
            if (p->info[i].nameId != -1)
                *p->info[i].em->getEmflg() |= EMFLG_ALWAYS_MOVE;
            em->setBlockNo(getPosBlockNo(em->pos, BLOCK_SIZE));
            EmCtrl.emArrayMovePushBack(em);
            em->ckCamDist();
            if (Game.get_pRoom()->startEvtFlag != 1) {
                if (p->unitNo != -1 && kyoukouEnemyCk(p->info[i].em->getEmType(), p->unit->data.side) == 1) {
                    if (unitWork)
                        p->info[i].em->setKyoukou(unitWork[p->unitNo].kyoukouTime);
                }
                if ((p->info[i].flag & EM_INFO_BOSS) && unitWork[p->unitNo].data.dieTime != -1) {
                    if (unitWork[p->unitNo].data.dieTime < 45 * 60) {
                        Game.get_pRoom()->get_pCockpit()->sendMsg(RoomBase::MSG_FRIEND_SAVED,
                            msgNo[3] + RoomBase::MSG_FRIEND_SAVED + 1, cCockpit::MSG_NONE);
                        msgNo[3]++;
                        if (msgNo[3] >= 3)
                            msgNo[3] = 0;
                    }
                    if (getNaviMapEffect(p->unitNo) == NAVI_EFFECT_BLINK)
                        pEmGroupInfo->setNaviMapEffect(p->unitNo, NAVI_EFFECT_NONE);
                    unitWork[p->unitNo].data.dieTime = -1;
                }
            }
            p->info[i].flag |= EM_INFO_ACTIVE;
            if (!(p->info[i].flag & EM_INFO_PL)) {
                if (p->unit) {
                    if (p->unit->data.side == SIDE_FRIEND) {
                        if (p->info[i].nameId != -1)
                            em->setLifeBarType(LIFE_BAR_FRIEND_BUSYOU);
                        else
                            em->setLifeBarType(LIFE_BAR_NONE);
                    } else {
                        if (p->info[i].nameId != -1)
                            em->setLifeBarType(LIFE_BAR_BUSYOU);
                        else
                            em->setLifeBarType(LIFE_BAR_ZAKO);
                    }
                } else {
                    em->setLifeBarType(LIFE_BAR_ZAKO);
                }
            } else {
                ((cPl *)em)->setEmPlAtkTblNo(p->info[i].atkTblNo);
            }
            if (*em->getEmflg() & EMFLG_NO_TARGET)
                em->setLifeBarType(LIFE_BAR_NONE);
            if (!em->check_EmPl())
                em->r0_init();
            if (gameStart == 0)
                return;
        } else if (p->info[i].em) {
            enemyDraw(&p->info[i]);
        }
    }
    p->flag |= GROUP_POS_FREE;
    DelEmGroupInfo_act_wait(p);
    AddEmGroupInfo_act(p);
    if (gameStart == 0)
        return;
    p = next;
    if (p)
        goto nextGroup;
    gameStart = 0;
}

/* Makes the models of a whole group for a scripted event. */
void cEmGroupInfo::evtEmWorkCreate_Unique_em_id(u32 emId)
{
    VEC rotOfs;
    VEC pos;
    VEC ofs;
    VEC ang;
    MTX mat; /* never set */
    EM_GROUP_INFO *p = pEmGroupInfo->getEmGroupInfo_Unique_em_id(emId);

    for (u32 i = 0; i < p->infoNum; i++) {
        cEnemyHuman *em;

        ofs[0] = EmGroupSetType[p->formation][i][0];
        ofs[1] = 0;
        ofs[2] = EmGroupSetType[p->formation][i][1];
        ofs[3] = 1.0f;
        ang[0] = 0;
        ang[1] = p->angle;
        ang[2] = 0;
        ang[3] = 1.0f;
        sceVu0ApplyMatrix(rotOfs, mat[0], ofs);
        pos[0] = p->pos[0] + rotOfs[0];
        pos[1] = p->pos[1];
        pos[2] = p->pos[2] + rotOfs[2];
        pos[3] = 1.0f;
        if (p->info[i].flag & EM_INFO_NO_DEL) {
            if (p->info[i].flag & EM_INFO_PL) {
                cPl *pl = (cPl *)p->info[i].em;

                pl->Initialize();
                if (!(*pl->getEmflg() & EMFLG_FRIEND)) {
                    pl->cParts::scale[0] -= 0.15f;
                    pl->cParts::scale[1] -= 0.15f;
                    pl->cParts::scale[2] -= 0.15f;
                }
                noDelDispOn(&p->info[i], pos, ang);
                pl->ShowSignal();
                for (int j = 0; j < cPl::WEP_MAX; j++) {
                    if (pl->plWep[j])
                        pl->plWep[j]->Initialize();
                }
            } else {
                noDelDispOn(&p->info[i], pos, ang);
            }
            em = p->info[i].em;
            copyVec(p->unit->pos, em->getWorldPos());
            workId++;
            if (workId >= EM_NUM_MAX)
                workId = 0;
            em->setWorkId(workId);
            p->info[i].em->kageDispSet(1);
        } else {
            if (EmCtrl.getEmWorkType((eEmId)p->info[i].id) == 0) {
                em = stock[0].getLast();
                if (!em) {
                    /* without free memory em stays NULL */
                    if (Memory.getHeapRest(cMemory::HEAP_ENEMY))
                        em = (cEnemyHuman *)EmCtrl.CreateEm((eEmId)p->info[i].id, 0);
                } else {
                    stock[0].del(em);
                    EmCtrl.CopyEm_Zako((eEmId)p->info[i].id, em);
                }
            } else {
                if (Memory.getHeapRest(cMemory::HEAP_ENEMY)) {
                    em = (cEnemyHuman *)EmCtrl.CreateEm((eEmId)p->info[i].id, 0);
                } else {
                    em = stock[0].getLast();
                    if (em)
                        stock[0].del(em);
                    Memory.set_heapKindCheckFlag(1);
                    Memory.freeHeapKindCheck(em, cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 2256);
                    Memory.set_heapKindCheckFlag(0);
                    delete em;
                    em = (cEnemyHuman *)EmCtrl.CreateEm((eEmId)p->info[i].id, 0);
                }
            }
            copyVec(em->pos, pos);
            copyVec(em->oldPos, pos);
            copyVec(em->ang, ang);
            workId++;
            if (workId >= EM_NUM_MAX)
                workId = 0;
            em->setWorkId(workId);
            em->Initialize();
        }
        copyVec(em->groupOfs, ofs);
        copyVec(em->basePos, em->pos);
        em->basePos[3] = 1.0f;
        em->baseBlockNo = EmCtrl.getBlockNo(p->pos);
        em->uniqueId = p->info[i].emId;
        em->set_Group(p);
        em->allClearGroupMemberPtr();
        if (p->leaderNo == i)
            em->setGroupManagerPtr_2(NULL);
        else
            em->setGroupManagerPtr_2(p->info[p->leaderNo].em);
        em->SetAlpha(cObj::ALPHA_OPAQUE);
        em->variant = p->info[i].variant;
        p->info[i].em = em;
        em->setHp(p->info[i].initHp);
        p->info[i].em->setHpNoInit(p->info[i].hp);
        *p->info[i].em->getEmflg() |= p->emflg;
        if (p->info[i].nameId != -1)
            *p->info[i].em->getEmflg() |= EMFLG_ALWAYS_MOVE;
        em->setBlockNo(getPosBlockNo(em->pos, BLOCK_SIZE));
        em->ckCamDist();
        if (!em->check_EmPl()) {
            cEmBase *base = (cEmBase *)em;

            base->r0_init();
            if (base->getWep00Ptr()) {
                base->getWep00Ptr()->r0_init();
                base->getWep00Ptr()->r0_init();
            }
            if (base->getWep01Ptr()) {
                base->getWep01Ptr()->r0_init();
                base->getWep01Ptr()->r0_init();
            }
        } else {
            cPl *pl = (cPl *)p->info[i].em;

            pl->Main();
            for (int j = 0; j < cPl::WEP_MAX; j++) {
                if (pl->plWep[j])
                    pl->plWep[j]->Main();
            }
        }
    }
}

/* The scripted event is over: removes the models of evtEmWorkCreate_Unique_em_id again. */
void cEmGroupInfo::evtEmWorkReset_Unique_em_id(u32 emId)
{
    EM_GROUP_INFO *p = pEmGroupInfo->getEmGroupInfo_Unique_em_id(emId);

    for (u32 i = 0; i < p->infoNum; i++) {
        if (p->info[i].flag & EM_INFO_NO_DEL) {
            if (p->info[i].flag & EM_INFO_PL) {
                cPl *pl = (cPl *)p->info[i].em;

                for (int j = 0; j < cPl::WEP_MAX; j++) {
                    if (pl->plWep[j])
                        pl->plWep[j]->Release();
                }
                pl->Release();
                pl->plEventFlagOn();
                if (!(*pl->getEmflg() & EMFLG_FRIEND)) {
                    pl->cParts::scale[0] += 0.15f;
                    pl->cParts::scale[1] += 0.15f;
                    pl->cParts::scale[2] += 0.15f;
                }
                noDelDispOff(&p->info[i]);
            } else {
                noDelDispOff(&p->info[i]);
            }
        } else {
            cEmBase *em = (cEmBase *)p->info[i].em;

            if (em) {
                if (!(*em->getEmBaseFlg() & EMBASEFLG_RELEASED))
                    em->Release();
                em->deleteWepWork();
                if (em->getWorkType() == WORK_TYPE_ZAKO) {
                    stock[em->getWorkType()].add(p->info[i].em);
                } else {
                    Memory.set_heapKindCheckFlag(1);
                    Memory.freeHeapKindCheck(p->info[i].em, cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 2669);
                    Memory.set_heapKindCheckFlag(0);
                    delete p->info[i].em;
                }
                p->info[i].em = NULL;
            }
        }
    }
}

/* The groups whose models are in memory: finds out who is defeated, sends the messages of the leaders, and removes models
   that are no longer needed. */
void cEmGroupInfo::move_act()
{
    EM_GROUP_INFO *next;

    if (!actFirst)
        return;
    for (EM_GROUP_INFO *p = actFirst; p; p = next) {
        int del = 1;

        next = p->next;
        p->camDist = 0;
        for (int i = p->infoNum - 1; i >= 0; i--) {
            if (!(p->info[i].flag & EM_INFO_ACTIVE))
                continue;
            if ((*p->info[i].em->getEmflg() & EMFLG_DIE) && Game.get_pRoom()->startEvtFlag != 1)
                p->info[i].flag |= EM_INFO_GONE;
            if (p->info[i].em->isEmDie() && Game.get_pRoom()->startEvtFlag != 1) {
                p->info[i].flag |= EM_INFO_DEAD;
                if (p->info[i].flag & EM_INFO_BOSS) {
                    unitWork[p->unitNo].bossDead = 1;
                    if (ckTekiBusyou(p->info[i].nameId)) {
                        if (!(p->info[i].flag & EM_INFO_PANIC)) {
                            unitWork[p->unitNo].kyoukouTime = 60 * 60;
                            for (EM_GROUP_INFO **it = unitWork[p->unitNo].group.begin(); it != unitWork[p->unitNo].group.end(); it++) {
                                EM_GROUP_INFO *g = *it;

                                /* a slip: these are the members of p each time, not those of g */
                                for (int j = 0; j < GROUP_EM_MAX; j++) {
                                    if (p->info[j].em && kyoukouEnemyCk(p->info[j].em->emType, p->unit->data.side) == 1)
                                        p->info[j].em->setKyoukou(unitWork[g->unitNo].kyoukouTime);
                                }
                            }
                            for (int j = 0; j < GENE_HOZON_MAX; j++) {
                                if (geneHozon[j].group && geneHozon[j].emId == p->info[i].emId) {
                                    EM_GROUP_INFO &g = *geneHozon[j].group;

                                    switch (g.state) {
                                    case GROUP_WAIT:
                                        clrGeneHozon(j);
                                        break;
                                    case GROUP_ACT_WAIT:
                                    case GROUP_ACT:
                                        for (int k = 0; k < GROUP_EM_MAX; k++) {
                                            if (g.info[k].em && kyoukouEnemyCk(g.info[k].em->emType, g.unit->data.side) == 1)
                                                g.info[k].em->setKyoukou(60 * 60);
                                        }
                                        g.flag |= GROUP_REMOVE;
                                        break;
                                    }
                                }
                            }
                            p->info[i].flag |= EM_INFO_PANIC;
                        }
                        if (!(p->info[i].flag & EM_INFO_NO_LAST_MSG)) {
                            int answer = cCockpit::MSG_NONE;
                            u32 line;

                            if (p->info[i].flag & EM_INFO_PL) {
                                answer = p->info[i].nameId + RoomBase::MSG_BOSS_DIE_PL;
                            } else if (p->info[i].nameId < 10) {
                                switch (soldierMsgNo) {
                                case 5:
                                    if (nameDead[1]) {
                                        answer = RoomBase::MSG_BOSS_DIE_ANSWER + 2;
                                    } else {
                                        line = (GameRnd() & 1) + RoomBase::MSG_BOSS_DIE_ANSWER;
                                        answer = soldierMsgNo * 2 + line;
                                    }
                                    break;
                                case 6:
                                    if (nameDead[2]) {
                                        answer = RoomBase::MSG_BOSS_DIE_ANSWER + 4;
                                    } else {
                                        line = (GameRnd() & 1) + RoomBase::MSG_BOSS_DIE_ANSWER;
                                        answer = soldierMsgNo * 2 + line;
                                    }
                                    break;
                                default:
                                    line = (GameRnd() & 1) + RoomBase::MSG_BOSS_DIE_ANSWER;
                                    answer = soldierMsgNo * 2 + line;
                                    break;
                                }
                                soldierMsgNo++;
                                if (soldierMsgNo >= 8)
                                    soldierMsgNo = 0;
                            }
                            if (!(p->info[i].keyFlag & KEY_BUSYOU)) {
                                if (ckSouDaiSyou(p->unitNo)) {
                                    Game.get_pRoom()->pCockpit->clearMsg();
                                    Game.get_pRoom()->pCockpit->setFinishMsg(p->info[i].nameId + RoomBase::MSG_BOSS_DIE);
                                }
                                send_Msg_Sp(p->info[i].nameId + RoomBase::MSG_BOSS_DIE, answer);
                            }
                        }
                        if (!Flg_ck(Sys.roomFlag, ROOM_FLAG_BOSS_DIE) && unitWork[p->unitNo].data.side == SIDE_ENEMY) {
                            if (pEmGroupInfo->ckNameTekiBusyou(p->info[i].nameId)) {
                                EmCtrl.nameEmDieNum++;
                                if (EmCtrl.nameEmDieNum == 4)
                                    Game.get_pRoom()->pCockpit->sendMsg(RoomBase::MSG_BOSS_DIE_4, cCockpit::MSG_NONE,
                                        cCockpit::MSG_NONE);
                                if (EmCtrl.nameEmDieNum == 8)
                                    Game.get_pRoom()->pCockpit->sendMsg(RoomBase::MSG_BOSS_DIE_8, cCockpit::MSG_NONE,
                                        cCockpit::MSG_NONE);
                            }
                        }
                    } else if (ckMikataBusyou(p->info[i].nameId)) {
                        if (!(p->info[i].keyFlag & KEY_BUSYOU) && !(p->info[i].flag & EM_INFO_NO_DIE_MSG)) {
                            Game.get_pRoom()->pCockpit->sendMsg(RoomBase::MSG_FRIEND_DIE,
                                msgNo[2] + RoomBase::MSG_FRIEND_DIE + 1, cCockpit::MSG_NONE);
                            msgNo[2]++;
                            if (msgNo[2] >= 3)
                                msgNo[2] = 0;
                        }
                        setFever();
                    }
                    if (p->info[i].nameId != -1) {
                        SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
                        if (p->unit->data.side == SIDE_ENEMY)
                            EmCtrl.bossDieNum++;
                    }
                    pEmGroupInfo->unitNaviMapDispSet(p->unitNo, 0, 1);
                    if (p->info[i].nameId != -1)
                        nameDead[p->info[i].nameId] = 1;
                    p->info[i].flag &= ~EM_INFO_BOSS;
                    /* Another enemy unit without a leader may change sides: the candidates are tried one after the other,
                       each with a chance of 1 in num, until one does */
                    u32 num = 0;
                    for (u32 j = 0; j < 4; j++) {
                        if (unitWork[p->unitNo].data.turnUnit[j])
                            num++;
                    }
                    num++;
                    u32 rate = 255 / num;
                    for (u32 j = 0; j < 4; j++) {
                        if (unitWork[p->unitNo].data.turnUnit[j] && unitWork[p->unitNo].data.side != SIDE_FRIEND &&
                            unitWork[unitWork[p->unitNo].data.turnUnit[j] - 1].data.side != SIDE_FRIEND &&
                            unitWork[unitWork[p->unitNo].data.turnUnit[j] - 1].bossDead && GameRnd() < rate) {
                            chengeUnitTekiMikata(unitWork[p->unitNo].data.turnUnit[j] - 1);
                            pEmGroupInfo->setNaviMapEffect(unitWork[p->unitNo].data.turnUnit[j] - 1, NAVI_EFFECT_GENERATE);
                            break;
                        }
                    }
                }
            } else {
                if ((p->info[i].flag & EM_INFO_BOSS) && unitWork[p->unitNo].rootState != UNIT_WALK)
                    copyVec(unitWork[p->unitNo].pos, p->info[i].em->pos);
                if ((p->info[i].flag & EM_INFO_BOSS) && p->info[i].nameId != -1 && Game.get_pRoom()->startEvtFlag != 1) {
                    if (EmCtrl.dmEmTime && EmCtrl.dmEmId == p->info[i].emId && p->info[i].id != EM_ID_PL_LAST &&
                        unitWork[p->unitNo].data.side == SIDE_ENEMY)
                        Game.get_pRoom()->pCockpit->setBossGauge(p->info[i].em);
                    if (!Flg_ck(Sys.stopFlag, STOP_MESSAGE_2) && !Flg_ck(Sys.roomFlag, ROOM_FLAG_BOSS_DIE) &&
                        (*p->info[i].em->getEmBaseFlg() & EMBASEFLG_TARGET_PL) && p->info[i].em->camDist < 200.0f &&
                        !(p->info[i].flag & EM_INFO_EVENT_WAIT)) {
                        u32 talkTime;

                        if (ckTekiBusyou(p->info[i].nameId)) {
                            if (!(p->flag & GROUP_BATTLE_MSG)) {
                                p->flag |= GROUP_BATTLE_MSG;
                                Scenario->call_Msg(p->info[i].nameId + RoomBase::MSG_BATTLE, 1);
                            }
                            if (p->info[i].em->getHp() < p->info[i].em->getInitHp() / 3 && !(p->flag & GROUP_LIFE_MSG)) {
                                p->flag |= GROUP_LIFE_MSG;
                                Scenario->call_Msg(p->info[i].nameId + RoomBase::MSG_LIFE_THIRD, 1);
                            }
                        }
                        if (!(p->info[i].flag & EM_INFO_PL)) {
                            talkTime = 600;
                            if (unitWork[p->unitNo].data.side == SIDE_ENEMY) {
                                u32 time = 60;

                                switch (Game.GetRealDifficulty()) {
                                case DIFFICULTY_EASY:
                                    break;
                                case DIFFICULTY_NORMAL:
                                    time = 30;
                                    break;
                                case DIFFICULTY_HARD:
                                    time = 30;
                                    break;
                                }
                                if (Game.get_pRoom()->get_gameFrameCnt() % time == 0 && !enemyRndSetOff)
                                    enemyRndSet(p->info[i].emId);
                            }
                        } else {
                            talkTime = 600;
                        }
                        if (Game.get_pRoom()->get_gameFrameCnt() % talkTime == 0 && ckTekiBusyou(p->info[i].nameId) &&
                            !Game.get_pRoom()->pCockpit->isMsgStacked(cCockpit::MSG_NONE)) {
                            if (p->info[i].talkNo < 10 && p->info[i].talkCount < 2) {
                                int said = 0;

                                switch (p->firstTalk) {
                                case 0:
                                    if (p->info[i].talkNo == 0) {
                                        Scenario->call_Msg(p->info[i].nameId * 2 + RoomBase::MSG_FIRST_TALK, 1);
                                        p->firstTalk++;
                                        said = 1;
                                    }
                                    break;
                                case 1:
                                    if (p->info[i].talkNo != 0) {
                                        Scenario->call_Msg(p->info[i].nameId * 2 + RoomBase::MSG_FIRST_TALK + 1, 1);
                                        p->firstTalk++;
                                        said = 1;
                                    }
                                    break;
                                }
                                if (!said) {
                                    Scenario->call_Msg(RoomBase::MSG_TALK + p->info[i].nameId * 10 + p->info[i].talkNo, 1);
                                    p->info[i].talkNo++;
                                }
                            } else if (p->info[i].talkCount < 2) {
                                p->info[i].talkNo = 0;
                                p->info[i].talkCount++;
                            }
                        }
                    }
                }
            }
            if (*p->info[i].em->getEmBaseFlg() & EMBASEFLG_NO_DEL)
                del = 0;
            p->camDist = p->info[i].em->camDist;
            *p->info[i].em->getEmBaseFlg() &= ~EMBASEFLG_NO_DEL;
        }
        if (p->timer > 0)
            p->timer--;
        if (p->flag & GROUP_KEEP)
            del = 0;
        if (p->timer > 0)
            del = 0;
        if (p->flag & GROUP_LEFT)
            del = 1;
        if (del) {
            /* Tadakatsu is not taken away: out of view for 720 frames, he appears elsewhere */
            if (p->info[0].id == EM_ID_PL_TOP + LORD_TADAKATSU && !p->info[0].em->isEmDie()) {
                geneWarpTime++;
                if (geneWarpTime > 720 && pEmGroupInfo->enemyGeneWarp(p)) {
                    if ((u8)Game.get_roomNo() == STAGE_MIKATAGAHARA && !Game.get_pRoom()->pCockpit->isMsgStacked(220))
                        Game.get_pRoom()->get_pCockpit()->sendMsg(220, GameRnd() % 5 + 208, cCockpit::MSG_NONE);
                }
            } else {
                delAct(p);
            }
        } else {
            if (p->info[0].id == EM_ID_PL_TOP + LORD_TADAKATSU)
                geneWarpTime = 0;
            for (u32 i = 0; i < p->infoNum; i++)
                enemyDraw(&p->info[i]);
        }
    }
}

/* A new group appears at a spawn point in the view of the camera, more than 250 away. emId: the leader that it belongs to. */
void cEmGroupInfo::enemyRndSet(u32 emId)
{
    VEC pos;
    VEC camPos;
    VEC camAng;

    copyVec(camPos, CamWork.get_pos());
    copyVec(camAng, CamWork.get_ang());
    for (int i = 0; i < clipBlockNum; i++) {
        int no = clipBlock[i].no;

        if (no == PlCtrl.get_pPl()->getBlockNo())
            continue;
        int bx = no % BLOCK_LINE_NUM;
        int bz = no / BLOCK_LINE_NUM;

        pos[0] = bx * BLOCK_SIZE + BLOCK_SIZE / 2;
        pos[2] = bz * BLOCK_SIZE + BLOCK_SIZE / 2;
        if (Dest_ck(camPos, camAng[1], pos, PI / 6.0f) && clipBlock[i].dist > 250.0f) {
            SET_GENE_BLOCK *gene = cSetG.Get_SetGeneData(no);

            if (gene && gene->num) {
                pEmGroupInfo->setGroup(gene->data, emId);
                break;
            }
        }
    }
}

/* Moves a group that the camera has not seen for a while (Tadakatsu) to such a spawn point, high in the air. */
int cEmGroupInfo::enemyGeneWarp(EM_GROUP_INFO *p)
{
    VEC pos;
    VEC camPos;
    VEC camAng;

    copyVec(camPos, CamWork.get_pos());
    copyVec(camAng, CamWork.get_ang());
    for (int i = 0; i < clipBlockNum; i++) {
        int no = clipBlock[i].no;

        if (no == PlCtrl.get_pPl()->getBlockNo())
            continue;
        int bx = no % BLOCK_LINE_NUM;
        int bz = no / BLOCK_LINE_NUM;

        pos[0] = bx * BLOCK_SIZE + BLOCK_SIZE / 2;
        pos[2] = bz * BLOCK_SIZE + BLOCK_SIZE / 2;
        if (Dest_ck(camPos, camAng[1], pos, PI / 6.0f) && clipBlock[i].dist > 250.0f) {
            SET_GENE_BLOCK *gene = cSetG.Get_SetGeneData(no);

            if (gene && gene->num) {
                VEC target;

                p->pos[0] = gene->data->x;
                p->pos[2] = gene->data->z;
                p->pos[3] = 1.0f;
                p->pos[1] = GetPosY(p->pos, ATARI_GROUND) + 300.0f;
                copyVec(target, CamWork.get_pos());
                p->angle = Muki_plus_y(p->pos, target, 0, PI);
                copyVec(p->info[0].em->pos, p->pos);
                copyVec(p->info[0].em->oldPos, p->pos);
                p->info[0].em->ang[1] = p->angle;
                p->info[0].em->PartsInit();
                return 1;
            }
        }
    }
    return 0;
}

/* Hides an enemy whose model stays in memory. */
void cEmGroupInfo::noDelDispOff(EM_INFO *info)
{
    cEnemyHuman *em = info->em;

    if (em->uma) {
        em->uma->HideSuspend();
        copyVec(em->uma->get_oldWMat()[0], em->uma->getWMat2()[0]);
        copyVec(em->uma->get_oldWMat()[1], em->uma->getWMat2()[1]);
        copyVec(em->uma->get_oldWMat()[2], em->uma->getWMat2()[2]);
        copyVec(em->uma->get_oldWMat()[3], em->uma->getWMat2()[3]);
        *em->uma->getEmflg() |= EMFLG_NO_HIT;
        em->uma->dispOff = 1;
    }
    if (!(info->flag & EM_INFO_PL)) {
        em->kageDispSet(0);
        em->HideSuspend();
        effect_sys.eff_disp(0, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, em);
    }
    copyVec(em->get_oldWMat()[0], em->getWMat2()[0]);
    copyVec(em->get_oldWMat()[1], em->getWMat2()[1]);
    copyVec(em->get_oldWMat()[2], em->getWMat2()[2]);
    copyVec(em->get_oldWMat()[3], em->getWMat2()[3]);
}

/* Shows such an enemy again, at another position. */
void cEmGroupInfo::noDelDispOn(EM_INFO *info, f32 *pos, f32 *ang)
{
    cPl *em = (cPl *)info->em;

    if (!(info->flag & EM_INFO_PL)) {
        effect_sys.eff_disp(1, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, em);
        em->ShowSignal();
        em->kageDispSet(1);
    }
    if (!em->uma) {
        copyVec(em->pos, pos);
        copyVec(em->oldPos, pos);
        copyVec(em->ang, ang);
        em->PartsInit();
        copyVec(em->getOldWorldPos(), em->getWorldPos());
    } else {
        copyVec(em->uma->pos, pos);
        copyVec(em->uma->oldPos, pos);
        copyVec(em->uma->ang, ang);
        em->uma->PartsInit();
        em->pos[0] = 0;
        em->pos[1] = 1.5f;
        em->pos[2] = 1.0f;
        em->ang[0] = 0;
        em->ang[1] = 0;
        em->ang[2] = 0;
        em->umaQuickReStart();
        em->attachParent(em->uma, UMA_PARTS_SEAT);
        em->PartsInit();
        copyVec(em->getOldWorldPos(), em->getWorldPos());
        copyVec(em->uma->getOldWorldPos(), em->uma->getWorldPos());
        copyVec(em->pos, em->getWorldPos());
        copyVec(em->oldPos, em->getWorldPos());
        em->uma->ShowSignal();
    }
}

/* Removes the models of a group from memory and puts the group back into the cells of the grid. */
void cEmGroupInfo::delAct(EM_GROUP_INFO *p)
{
    u32 dieNum;

    for (dieNum = 0; dieNum < p->infoNum; dieNum++) {
        if (p->info[dieNum].flag & EM_INFO_DEAD)
            p->info[dieNum].flag |= EM_INFO_GONE;
        if (!(p->info[dieNum].flag & EM_INFO_ACTIVE))
            continue;
        if (!(*p->info[dieNum].em->getEmflg() & EMFLG_DIE))
            break;
    }
    if (dieNum == p->infoNum)
        p->flag |= GROUP_BEATEN;
    for (int i = p->infoNum - 1; i >= 0; i--) {
        if (!(p->info[i].flag & EM_INFO_ACTIVE))
            continue;
        if (p->flag & GROUP_POS_FREE) {
            if (i != 0) {
                if (lengthXZ(p->pos, p->info[i].em->oldPos) > 200.0f)
                    p->flag &= ~GROUP_POS_FREE;
            }
        }
        copyVec(p->pos, p->info[i].em->oldPos);
        copyVec(p->info[i].pos, p->info[i].em->oldPos);
        p->info[i].angle = p->info[i].em->ang[1];
        p->info[i].hp = p->info[i].em->getHp();
        p->info[i].spType = p->info[i].em->spType;
        p->info[i].basaraUpTime = p->info[i].em->getBasaraUpTime();
        p->info[i].offFrame = Game.get_pRoom()->get_gameFrameCnt();
        if (p->info[i].em->getDevilTimer() > 0)
            EmCtrl.subDevilModeNum();
        EmCtrl.emArrayMoveErase(p->info[i].em);
        if (p->flag & GROUP_REMOVE)
            delUnit(p);
        if (p->info[i].flag & EM_INFO_NO_DEL) {
            if (p->info[i].flag & EM_INFO_PL) {
                cPl *pl = (cPl *)p->info[i].em;

                for (int j = 0; j < cPl::WEP_MAX; j++) {
                    if (pl->plWep[j])
                        pl->plWep[j]->Release();
                }
                pl->Release();
                noDelDispOff(&p->info[i]);
            } else {
                noDelDispOff(&p->info[i]);
            }
        } else {
            cEmBase *em = (cEmBase *)p->info[i].em;

            if (!(*em->getEmBaseFlg() & EMBASEFLG_RELEASED))
                em->Release();
            em->deleteWepWork();
            if (em->getWorkType() == WORK_TYPE_ZAKO) {
                stock[em->getWorkType()].add(p->info[i].em);
            } else {
                Memory.set_heapKindCheckFlag(1);
                Memory.freeHeapKindCheck(p->info[i].em, cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3481);
                Memory.set_heapKindCheckFlag(0);
                delete p->info[i].em;
            }
            p->info[i].em = NULL;
        }
        p->info[i].flag &= ~EM_INFO_ACTIVE;
    }
    emNum -= p->liveNum;
    DelEmGroupInfo_act(p);
    if (p->flag & GROUP_GENE) {
        if (p->flag & GROUP_BEATEN)
            p->flag |= GROUP_REMOVE;
    }
    if (p->flag & GROUP_REMOVE) {
        AddEmGroupInfo_die(p);
    } else {
        int blockNo = EmCtrl.getBlockNo(p->pos);

        setArray(p, blockNo);
        p->state = GROUP_WAIT;
        p->blockNo = blockNo + 1;
    }
}

void cEmGroupInfo::memCk()
{
}

/* Removes the models of all groups; those that the camera sees get new ones. */
void cEmGroupInfo::allGameWaitDel()
{
    for (int i = 0; i < groupNum; i++) {
        switch (group[i].state) {
        case GROUP_DELETED:
        case GROUP_DIE:
            break;
        default:
            gameWaitDel(&group[i], 1);
            if (group[i].state == GROUP_DELETED) {
                int blockNo = EmCtrl.getBlockNo(group[i].pos);

                setArray(&group[i], blockNo);
                group[i].blockNo = blockNo + 1;
                group[i].state = GROUP_WAIT;
            }
            break;
        }
    }
}

/* Takes a group out of the list it is in, whatever its state, and removes its models; with kind = 0 a group in the list
   of move_act() stays there. */
void cEmGroupInfo::gameWaitDel(EM_GROUP_INFO *p, u8 kind)
{
    switch (p->state) {
    case GROUP_WAIT:
        EmCtrl.getBlockNo(p->pos);
        delArray(p, p->blockNo - 1);
        p->blockNo = 0;
        p->state = GROUP_DELETED;
        break;
    case GROUP_ACT_WAIT:
        DelEmGroupInfo_act_wait(p);
        for (int i = p->infoNum - 1; i >= 0; i--) {
            if (!(p->info[i].flag & EM_INFO_ACTIVE))
                continue;
            EmCtrl.emArrayMoveErase(p->info[i].em);
            if (p->flag & GROUP_REMOVE)
                delUnit(p);
            if (p->info[i].flag & EM_INFO_NO_DEL) {
                if (p->info[i].flag & EM_INFO_PL) {
                    cPl *pl = (cPl *)p->info[i].em;

                    for (int j = 0; j < cPl::WEP_MAX; j++) {
                        if (pl->plWep[j])
                            pl->plWep[j]->Release();
                    }
                    pl->Release();
                    noDelDispOff(&p->info[i]);
                } else {
                    noDelDispOff(&p->info[i]);
                }
            } else {
                cEmBase *em = (cEmBase *)p->info[i].em;

                if (!(*em->getEmBaseFlg() & EMBASEFLG_RELEASED))
                    em->Release();
                em->deleteWepWork();
                if (em->getWorkType() == WORK_TYPE_ZAKO) {
                    stock[em->getWorkType()].add(p->info[i].em);
                } else {
                    Memory.set_heapKindCheckFlag(1);
                    Memory.freeHeapKindCheck(p->info[i].em, cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3676);
                    Memory.set_heapKindCheckFlag(0);
                    delete p->info[i].em;
                }
                p->info[i].em = NULL;
            }
            p->info[i].flag &= ~EM_INFO_ACTIVE;
        }
        emNum -= p->liveNum;
        if (p->flag & GROUP_REMOVE)
            AddEmGroupInfo_die(p);
        else
            p->state = GROUP_DELETED;
        break;
    case GROUP_ACT:
        if (kind) {
            delAct(p);
            if (p->state == GROUP_WAIT) {
                delArray(p, p->blockNo - 1);
                p->blockNo = 0;
                p->state = GROUP_DELETED;
            }
        }
        break;
    case GROUP_DELETED:
    case GROUP_DIE:
        break;
    }
}

static inline EM_MOVEING *getUmaWork(cEmCtrl *ctrl)
{
    EM_MOVEING *work = &ctrl->umaWork[ctrl->umaWorkNum];

    ctrl->umaWorkNum++;
    return work;
}

/* Adds an enemy and what it carries to the list of objects to draw. */
void cEmGroupInfo::enemyDraw(EM_INFO *info)
{
    if (Flg_ck(Sys.stopFlag, STOP_EM_DISP))
        return;
    if (info->flag & EM_INFO_ACTIVE) {
        if (*info->em->getEmflg() & (EMFLG_UMA | EMFLG_OBJECT)) {
            EM_MOVEING *work = getUmaWork(&EmCtrl);

            work->em = info->em;
            work->prev = NULL;
            work->next = NULL;
            EmCtrl.umaList.add(work);
        }
        info->em->em_Hide_OldSet();
        if (!info->em->check_em_Hide()) {
            if (info->em->state & cObj::OBJ_SHOW) {
                EmCtrl.emArrayPushBack(info->em);
                if (info->em->uma)
                    EmCtrl.emArrayPushBack(info->em->uma);
            }
            if (info->flag & EM_INFO_PL) {
                cPl *pl = (cPl *)info->em;

                for (int i = 0; i < cPl::WEP_MAX; i++) {
                    if (pl->plWep[i] && (pl->plWep[i]->state & cObj::OBJ_SHOW))
                        EmCtrl.emArrayPushBack(pl->plWep[i]);
                }
                if (*pl->getEmflg() & EMFLG_FRIEND)
                    EmCtrl.friendEmPlNum++;
                if (*pl->getEmflg() & EMFLG_ENEMY)
                    EmCtrl.tekiEmPlNum++;
            } else {
                cEmBase *em = (cEmBase *)info->em;

                if (em->getWep00Ptr() && (em->getWep00Ptr()->state & cObj::OBJ_SHOW))
                    EmCtrl.emArrayPushBack(em->getWep00Ptr());
                if (em->getWep01Ptr() && (em->getWep01Ptr()->state & cObj::OBJ_SHOW))
                    EmCtrl.emArrayPushBack(em->getWep01Ptr());
            }
            info->em->em_Hide_On();
        }
    }
}

void cEmGroupInfo::AddEmGroupInfo_act(EM_GROUP_INFO *p)
{
    p->state = GROUP_ACT;
    p->flag |= GROUP_IN_ACT;
    if (actLast) {
        actLast->next = p;
        p->prev = actLast;
        p->next = NULL;
        actLast = p;
    } else {
        actLast = p;
        actFirst = p;
        p->next = NULL;
        p->prev = NULL;
    }
}

/* Makes room for num models: of the groups with at least so many, the one farthest from the camera loses its models. 0 = done,
   -1 = no such group is farther away than p. */
int cEmGroupInfo::ckEmGroupInfo_act_wait(EM_GROUP_INFO *p, u32 num)
{
    if (actLast) {
        VEC pos;
        EM_GROUP_INFO *farthest = NULL;
        f32 dist = 0;

        copyVec(pos, CamWork.get_pos());
        f32 len = lengthXZ(p->pos, pos);
        for (EM_GROUP_INFO *q = actFirst; q; q = q->next) {
            if (q->flag & GROUP_FORCE)
                continue;
            if (q->infoNum < num)
                continue;
            if (dist < q->camDist) {
                dist = q->camDist;
                farthest = q;
            }
        }
        if (farthest) {
            if ((p->flag & GROUP_FORCE) || len < dist) {
                farthest->flag |= GROUP_LEFT;
                delAct(farthest);
                return 0;
            }
        }
    }
    return -1;
}

/* Sorts p into the list by its distance to the camera, the nearest first; but no group is put in front of the first one. */
void cEmGroupInfo::AddEmGroupInfo_act_wait(EM_GROUP_INFO *p)
{
    p->state = GROUP_ACT_WAIT;
    if (actWaitLast) {
        VEC pos;

        copyVec(pos, CamWork.get_pos());
        f32 len = lengthXZ(p->pos, pos);
        EM_GROUP_INFO *q = actWaitFirst;
        q = q->next;
        if (q) {
            EM_GROUP_INFO *next;

            do {
                next = q->next;
                if (lengthXZ(q->pos, pos) > len) {
                    p->next = q;
                    p->prev = q->prev;
                    q->prev = p;
                    if (p->prev)
                        p->prev->next = p;
                    else
                        actWaitFirst = p;
                    return;
                }
            } while ((q = next) != NULL);
        }
        actWaitLast->next = p;
        p->prev = actWaitLast;
        p->next = NULL;
        actWaitLast = p;
    } else {
        actWaitLast = p;
        actWaitFirst = p;
        p->next = NULL;
        p->prev = NULL;
    }
}

void cEmGroupInfo::AddEmGroupInfo_die(EM_GROUP_INFO *p)
{
    p->state = GROUP_DIE;
    if (dieLast) {
        dieLast->next = p;
        p->prev = dieLast;
        p->next = NULL;
        dieLast = p;
    } else {
        dieLast = p;
        dieFirst = p;
        p->next = NULL;
        p->prev = NULL;
    }
}

void cEmGroupInfo::DelEmGroupInfo_die(EM_GROUP_INFO *p)
{
    if (dieFirst) {
        if (p == dieFirst) {
            dieFirst = p->next;
            if (dieFirst) {
                dieFirst->prev = NULL;
                if (!dieFirst->next)
                    dieLast = dieFirst;
            } else {
                dieLast = NULL;
            }
        } else {
            EM_GROUP_INFO *before = p->prev;

            before->next = p->next;
            if (!before->next)
                dieLast = before;
            else
                p->next->prev = before;
        }
        p->next = NULL;
        p->prev = NULL;
    }
}

void cEmGroupInfo::DelEmGroupInfo_wait(EM_GROUP_INFO *p)
{
    p->flag &= ~GROUP_IN_WAIT;
    if (waitFirst) {
        if (p == waitFirst) {
            waitFirst = p->next;
            if (waitFirst) {
                waitFirst->prev = NULL;
                if (!waitFirst->next)
                    waitLast = waitFirst;
            } else {
                waitLast = NULL;
            }
        } else {
            EM_GROUP_INFO *before = p->prev;

            before->next = p->next;
            if (!before->next)
                waitLast = before;
            else
                p->next->prev = before;
        }
        p->next = NULL;
        p->prev = NULL;
    }
}

void cEmGroupInfo::DelEmGroupInfo_act(EM_GROUP_INFO *p)
{
    p->flag &= ~GROUP_IN_ACT;
    if (actFirst) {
        if (p == actFirst) {
            actFirst = p->next;
            if (actFirst) {
                actFirst->prev = NULL;
                if (!actFirst->next)
                    actLast = actFirst;
            } else {
                actLast = NULL;
            }
        } else {
            EM_GROUP_INFO *before = p->prev;

            before->next = p->next;
            if (!before->next)
                actLast = before;
            else
                p->next->prev = before;
        }
        p->next = NULL;
        p->prev = NULL;
    }
}

void cEmGroupInfo::DelEmGroupInfo_act_wait(EM_GROUP_INFO *p)
{
    if (actWaitFirst) {
        if (p == actWaitFirst) {
            actWaitFirst = p->next;
            if (actWaitFirst) {
                actWaitFirst->prev = NULL;
                if (!actWaitFirst->next)
                    actWaitLast = actWaitFirst;
            } else {
                actWaitLast = NULL;
            }
        } else {
            EM_GROUP_INFO *before = p->prev;

            before->next = p->next;
            if (!before->next)
                actWaitLast = before;
            else
                p->next->prev = before;
        }
        p->next = NULL;
        p->prev = NULL;
    }
}

void cEmGroupInfo::Event_RootStart_uniq(u32 emId, u32 rootNo, u8 kind, f32 speed)
{
    EM_GROUP_INFO *p = pEmGroupInfo->getEmGroupInfo_Unique_em_id(emId);

    Event_RootStart_Unit(p->unitNo, rootNo, kind, speed);
}

/* Makes a unit follow a route through the stage, starting at the point nearest to it. */
void cEmGroupInfo::Event_RootStart_Unit(u32 unitNo, u32 rootNo, u8 kind, f32 speed)
{
    if (unitNo < unitNum && unitWork) {
        if (set_RootUnitArray(&unitWork[unitNo]))
            return;
        cBR.SetBase_RootData(&unitWork[unitNo].root, rootNo);
        if (speed != ROOT_SPEED_DEFAULT)
            unitWork[unitNo].root.speed = speed;
        EM_GROUP_INFO **it = unitWork[unitNo].group.begin();
        for (u32 i = 0; i < unitWork[unitNo].group.size(); i++) {
            EM_GROUP_INFO *p = it[i];

            if (!p)
                continue;
            if (p->flag & GROUP_BEATEN)
                continue;
            p->rootState = UNIT_WALK;
            p->rootPosOn = 0;
            p->rootPosNo = 0;
            p->emflg |= EMFLG_ALWAYS_MOVE;
            if (get_EvtRootNearPoint(p->pos, &p->unit->root, p->rootPosNo))
                p->rootPosNo = 0;
            cBR.get_RootPoint(&p->unit->root, p->rootPosNo, p->rootPos);
            p->rootPosOn = 1;
            gameWaitDel(p, 0);
        }
        unitWork[unitNo].rootKind = kind;
    }
}

int cEmGroupInfo::set_RootUnitArray(EM_UNIT_MOVE *unit)
{
    if (!unit)
        return 1;
    for (int i = 0; i < MOVE_UNIT_MAX; i++) {
        if (moveUnit[i].on != 1) {
            moveUnit[i].on = 1;
            moveUnit[i].move = unit;
            return 0;
        }
    }
    return 1;
}

void cEmGroupInfo::Event_RootCancel_uniq(u32 emId)
{
    EM_GROUP_INFO *p = pEmGroupInfo->getEmGroupInfo_Unique_em_id(emId);

    Event_RootCancel_Unit(p->unitNo);
}

/* The soldiers of a group no longer follow a route. */
static inline void clrEventRoot(cEmGroupInfo::EM_GROUP_INFO *p)
{
    p->emflg &= ~EMFLG_ALWAYS_MOVE;
    for (int i = 0; i < p->infoNum; i++) {
        if (p->info[i].em && p->info[i].em->getNameId() == -1)
            *p->info[i].em->getEmflg() &= ~EMFLG_ALWAYS_MOVE;
    }
}

void cEmGroupInfo::Event_RootCancel_Unit(u32 unitNo)
{
    for (EM_GROUP_INFO **it = unitWork[unitNo].group.begin(); it != unitWork[unitNo].group.end(); it++) {
        EM_GROUP_INFO *p = *it;

        if (p->state == GROUP_DELETED)
            Set_GoalRoot_ClipOut(p);
        else
            Set_GoalRoot_ClipIn(p);
        p->rootState = UNIT_STOPPED;
        p->unit->rootKind = 0;
        clrEventRoot(p);
    }
}

/* Gets the next point of the route once the last one is reached. 1 = there are no more points. */
int cEmGroupInfo::check_RootTarget(EM_GROUP_INFO *p)
{
    if (!p->rootPosOn) {
        if (!cBR.get_RootPoint(&p->unit->root, p->rootPosNo, p->rootPos))
            return 1;
        p->rootPosOn = 1;
        p->rootPosNo++;
    }
    return 0;
}

/* Moves a group without models along its route, for one frame. */
void cEmGroupInfo::RootMove_ClipOut(EM_GROUP_INFO *p)
{
    VEC move;
    f32 speed = p->unit->root.speed;

    if (speed != 0) {
        capVu0SubVectorXYZ(move, p->rootPos, p->pos);
        capVu0NormalizeW(move, move);
        capVu0ScaleVector(move, move, speed);
        capVu0AddVectorXYZ(p->pos, p->pos, move);
        for (int i = 0; i < p->infoNum; i++) {
            if (p->info[i].em) {
                if (p->info[i].em->uma) {
                    copyVec(p->info[i].em->uma->pos, p->pos);
                    copyVec(p->info[i].em->uma->oldPos, p->pos);
                    p->info[i].em->uma->PartsInit();
                    p->info[i].em->pos[0] = 0;
                    p->info[i].em->pos[1] = 1.5f;
                    p->info[i].em->pos[2] = 1.0f;
                    p->info[i].em->pos[3] = 1.0f;
                    p->info[i].em->PartsInit();
                    copyVec(p->info[i].em->pos, p->pos);
                    copyVec(p->info[i].em->oldPos, p->pos);
                } else {
                    copyVec(p->info[i].em->pos, p->pos);
                    copyVec(p->info[i].em->oldPos, p->pos);
                    p->info[i].em->PartsInit();
                }
            }
        }
    }
    Check_TargetRng(p);
}

void cEmGroupInfo::setOkRange(u32 unitNo, f32 range)
{
    unitWork[unitNo].okRange = range;
}

/* If the group is close enough to its point, check_RootTarget() gets the next one. */
void cEmGroupInfo::Check_TargetRng(EM_GROUP_INFO *p)
{
    f32 len = capVu0LengthAB(p->pos, p->rootPos);

    if (len < unitWork[p->unitNo].okRange)
        p->rootPosOn = 0;
}

/* Counts down the marks of the units on the map that end by themselves. */
void cEmGroupInfo::unitNaviMatpMove()
{
    if (Flg_ck(Sys.stopFlag, STOP_ENEMY))
        return;
    if (!unitWork)
        return;
    for (u32 i = 0; i < unitNum; i++) {
        unitWork[i].naviEffectOld = unitWork[i].naviEffect;
        unitWork[i].naviDispOld = unitWork[i].naviDisp;
        if (unitWork[i].naviEffectTime != 0 && unitWork[i].naviEffectTime != 0xFFFFFFFF && !Flg_ck(Sys.stopFlag, STOP_COCKPIT)) {
            unitWork[i].naviEffectTime--;
            if (unitWork[i].naviEffectTime == 0)
                setNaviMapEffect(i, NAVI_EFFECT_NONE);
        }
    }
}

/* What runs against the clock: panic, the attack orders of setFever(), units whose time runs out; then the units on a route. */
void cEmGroupInfo::move_EvtRoot()
{
    if (Flg_ck(Sys.stopFlag, STOP_ENEMY))
        return;
    if (!unitWork)
        return;
    if (kyoukouTime > 0) {
        kyoukouTime--;
        for (EM_GROUP_INFO *p = actFirst; p; p = p->next) {
            for (u32 i = 0; i < p->infoNum; i++) {
                if (p->info[i].em) {
                    if (p->unitNo != -1) {
                        if (unitWork[p->unitNo].data.side == kyoukouSide || kyoukouSide == KYOUKOU_BOTH) {
                            if (kyoukouEnemyCk(p->info[i].em->getEmType(), p->unit->data.side) == 1)
                                p->info[i].em->setKyoukou(kyoukouTime);
                        }
                    } else {
                        if (kyoukouEnemyCk(p->info[i].em->getEmType(), p->unit->data.side) == 1)
                            p->info[i].em->setKyoukou(kyoukouTime);
                    }
                }
            }
        }
    }
    if (feverTime > 0) {
        if (feverWait == 0) {
            feverTime--;
            EmCtrl.setBukaAtk(50);
            feverWait = 60;
        }
        feverWait--;
    }
    for (u32 i = 0; i < unitNum; i++) {
        if (unitWork[i].kyoukouTime > 0)
            unitWork[i].kyoukouTime--;
        if (unitWork[i].naviDisp == 1 && !(unitWork[i].flag & UNIT_DIE_TIMER)) {
            if (unitWork[i].data.dieTime > 0) {
                unitWork[i].data.dieTime--;
                if (unitWork[i].data.dieTime == 45 * 60) {
                    Game.get_pRoom()->pCockpit->sendMsg(RoomBase::MSG_FRIEND_HURRY, msgNo[0] + RoomBase::MSG_FRIEND_HURRY + 1,
                        cCockpit::MSG_NONE);
                    msgNo[0]++;
                    if (msgNo[0] >= 3)
                        msgNo[0] = 0;
                    pEmGroupInfo->setNaviMapEffect(i, NAVI_EFFECT_SHORT);
                }
                if (unitWork[i].data.dieTime == 20 * 60) {
                    Game.get_pRoom()->pCockpit->sendMsg(RoomBase::MSG_FRIEND_DANGER, msgNo[1] + RoomBase::MSG_FRIEND_DANGER + 1,
                        cCockpit::MSG_NONE);
                    msgNo[1]++;
                    if (msgNo[1] >= 3)
                        msgNo[1] = 0;
                    pEmGroupInfo->setNaviMapEffect(i, NAVI_EFFECT_BLINK);
                }
                if (unitWork[i].data.dieTime == 0) {
                    unitWork[i].timeOver = 1;
                    Game.get_pRoom()->pCockpit->sendMsg(RoomBase::MSG_FRIEND_DIE, msgNo[2] + RoomBase::MSG_FRIEND_DIE + 1,
                        cCockpit::MSG_NONE);
                    msgNo[2]++;
                    if (msgNo[2] >= 3)
                        msgNo[2] = 0;
                    pEmGroupInfo->unitDispSet(i, 0);
                    unitWork[i].data.dieTime = -1;
                }
            } else if (unitWork[i].timeOver != -1) {
                if (Game.get_pRoom()->pCockpit->isMsgPlay(RoomBase::MSG_FRIEND_DIE) ||
                    !Game.get_pRoom()->pCockpit->isMsgStacked(RoomBase::MSG_FRIEND_DIE)) {
                    pEmGroupInfo->unitNaviMapDispSet(i, 0, 1);
                    setFever();
                    unitWork[i].timeOver = -1;
                }
            }
        }
    }
    move_RootUnitArray();
}

static inline int isGroupDead(cEmGroupInfo::EM_GROUP_INFO *p)
{
    int dead = 1;

    for (u32 i = 0; i < p->infoNum; i++) {
        if (!(p->info[i].flag & cEmGroupInfo::EM_INFO_DEAD)) {
            dead = 0;
            break;
        }
    }
    return dead;
}

/* Moves the groups along the routes of their units: those in no list (GROUP_DELETED) by calculation only. A group out of
   view comes into this state, but one with models only after move_act() has removed them. */
void cEmGroupInfo::move_RootUnitArray()
{
    for (u32 i = 0; i < MOVE_UNIT_MAX; i++) {
        if (moveUnit[i].on == 0)
            continue;
        EM_GROUP_INFO *top = NULL;
        int end = 1;
        EM_GROUP_INFO **it = moveUnit[i].move->group.begin();

        for (u32 j = 0; j < moveUnit[i].move->group.size(); j++) {
            EM_GROUP_INFO *p = it[j];

            if (!p)
                continue;
            if (j == 0)
                top = p;
            if (isGroupDead(p)) {
                p->rootPosOn = 0;
                p->rootState = UNIT_STOPPED;
                continue;
            }
            if (p->rootState != UNIT_WALK)
                continue;
            int goal = check_RootTarget(p);

            if (p->state == GROUP_DELETED) {
                if (goal) {
                    if (p->unit->rootKind & ROOT_LOOP) {
                        p->rootPosNo = 0;
                    } else {
                        p->emflg &= ~EMFLG_ALWAYS_MOVE;
                        Set_GoalRoot_ClipOut(p);
                        p->rootState = UNIT_ARRIVED;
                        continue;
                    }
                }
                RootMove_ClipOut(p);
                if (check_ClipIn(p->pos) == 1 && check_MoveArrayIn(p->pos) == 1) {
                    Set_GoalRoot_ClipOut(p);
                } else {
                    if (!(p->unit->rootKind & ROOT_NO_WARP) && p->rootWait == 1)
                        check_PointRange_Out(p, 200.0f);
                    if (p->rootWait)
                        p->rootWait--;
                }
            } else {
                if (goal) {
                    if (p->unit->rootKind & ROOT_LOOP) {
                        p->rootPosNo = 0;
                    } else {
                        clrEventRoot(p);
                        Set_GoalRoot_ClipIn(p);
                        p->rootState = UNIT_ARRIVED;
                        continue;
                    }
                } else if (!(p->unit->rootKind & ROOT_NO_WARP)) {
                    if (Game.get_pRoom()->get_gameFrameCnt() % MOVE_UNIT_MAX == i) {
                        check_PointRange_In(p, 150.0f);
                        if (p == top && top->info[0].em)
                            copyVec(top->pos, top->info[0].em->getWorldPos());
                    }
                }
                Check_TargetRng(p);
                if (!check_ClipIn(p->pos) || !check_MoveArrayIn(p->pos)) {
                    gameWaitDel(p, 0);
                    p->rootWait = 180;
                }
            }
            end = 0;
        }
        if (top) {
            copyVec(top->unit->pos, top->pos);
            top->unit->rootState = top->rootState;
        }
        if (end)
            moveUnit[i].on = 0;
    }
}

/* Finds the point of the route that is nearest to pos. 1 = the route has no points. */
int cEmGroupInfo::get_EvtRootNearPoint(f32 *pos, UNIT_ROOT_DATA *root, u16 &no)
{
    VEC point = { 0.0f, 0.0f, 0.0f, 1.0f };
    VEC now;
    int nearNo = -1;
    f32 dist = 99999.9f;

    copyVec(now, pos);
    now[1] = 0;
    for (u16 i = 0; i < root->posNum; i++) {
        point[0] = root->pos[i].x;
        point[2] = root->pos[i].z;
        f32 len = capVu0LengthAB(now, point);
        if (len < dist) {
            dist = len;
            nearNo = i;
        }
    }
    if (nearNo == -1)
        return 1;
    no = nearNo;
    return 0;
}

/* Moves a group without models straight to its next point if that is farther away than range. */
int cEmGroupInfo::check_PointRange_Out(EM_GROUP_INFO *p, f32 range)
{
    VEC pos;

    if (cBR.get_RootPoint(&p->unit->root, p->rootPosNo, pos)) {
        if (capVu0LengthAB(p->pos, pos) < range)
            return 1;
        Group_warp_Group(p, pos);
        return 0;
    }
    return 1;
}

/* A group with models continues from the nearest point of the route if its current one is farther away than range. */
int cEmGroupInfo::check_PointRange_In(EM_GROUP_INFO *p, f32 range)
{
    if (capVu0LengthAB(p->pos, p->rootPos) < range)
        return 1;
    check_NearPointRootData(p);
    return 0;
}

void cEmGroupInfo::check_NearPointRootData(EM_GROUP_INFO *p)
{
    u16 no;

    if (!get_EvtRootNearPoint(p->pos, &p->unit->root, no))
        p->rootPosNo = no;
    if (cBR.get_RootPoint(&p->unit->root, p->rootPosNo, p->rootPos) == 1) {
        p->rootPosOn = 1;
        p->rootPosNo++;
    } else {
        p->rootPosOn = 0;
    }
}

/* A group without models stops following its route and waits in the cell of the grid that it is in. */
void cEmGroupInfo::Set_GoalRoot_ClipOut(EM_GROUP_INFO *p)
{
    p->flag &= ~GROUP_POS_FREE;
    p->angle = getWorldDirY2(p->pos, p->rootPos);
    directGroupSet_Pos(p, p->pos, 1);
}

/* A group with models stops following its route; its present position becomes its base. */
void cEmGroupInfo::Set_GoalRoot_ClipIn(EM_GROUP_INFO *p)
{
    for (int i = 0; i < p->infoNum; i++) {
        cEnemyHuman *em = p->info[i].em;

        if (em) {
            copyVec(em->basePos, p->pos);
            em->basePos[3] = 1.0f;
            em->baseBlockNo = EmCtrl.getBlockNo(p->pos);
        }
    }
}

/* Whether the camera sees pos and its cell of the grid is one of those that are drawn. */
int cEmGroupInfo::check_ClipIn(f32 *pos)
{
    VEC camPos;

    if (!CamWork.CheckViewVolumeXZEm(pos, 1.0f, 0))
        return 0;
    copyVec(camPos, CamWork.get_pos());
    int x = (int)(camPos[0] / BLOCK_SIZE);
    int z = (int)(camPos[2] / BLOCK_SIZE);
    int blockNo = EmCtrl.getBlockNo(pos);
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        if (g_rScr->GetDrawBlockIndexByIndex(i, x, z) == blockNo)
            return 1;
    }
    return 0;
}

/* Whether the camera is near enough to pos for models. */
int cEmGroupInfo::check_MoveArrayIn(f32 *pos)
{
    VEC camPos;
    VEC place;

    copyVec(camPos, CamWork.get_pos());
    camPos[1] = 0;
    copyVec(place, pos);
    place[1] = 0;
    if (capVu0LengthAB(camPos, place) < 500.0f)
        return 1;
    return 0;
}

void cEmGroupInfo::Group_warp_uniq(u32 emId, f32 *pos)
{
    Group_warp_Group(getEmGroupInfo_Unique_em_id(emId), pos);
}

/* Removes the models of a group and moves it to another position. */
void cEmGroupInfo::Group_warp_Group(EM_GROUP_INFO *p, f32 *pos)
{
    if (p) {
        copyVec(p->pos, pos);
        p->flag &= ~GROUP_POS_FREE;
        gameWaitDel(p, 1);
        for (int i = 0; i < p->infoNum; i++) {
            cEmBase *em = (cEmBase *)p->info[i].em;

            if (em) {
                p->info[i].flag &= ~EM_INFO_ACTIVE;
                if (!(p->info[i].flag & EM_INFO_NO_DEL)) {
                    em->Release();
                    em->deleteWepWork();
                } else if (p->info[i].flag & EM_INFO_PL) {
                    cPl *pl = (cPl *)em;

                    for (int j = 0; j < cPl::WEP_MAX; j++) {
                        if (pl->plWep[j])
                            pl->plWep[j]->Release();
                    }
                    pl->Release();
                    noDelDispOff(&p->info[i]);
                } else {
                    noDelDispOff(&p->info[i]);
                }
            }
        }
        directGroupSet_Pos(p, pos, 0);
    }
}

void cEmGroupInfo::Unit_warp_uniq(u32 emId, f32 *pos)
{
    EM_GROUP_INFO *p = getEmGroupInfo_Unique_em_id(emId);

    Unit_warp_Unit(p->unitNo, pos);
}

/* Takes a whole unit away and lets it appear again at pos. */
void cEmGroupInfo::Unit_warp_Unit(u32 unitNo, f32 *pos)
{
    if (unitNo < unitNum) {
        EM_GROUP_INFO **it = unitWork[unitNo].group.begin();

        if (it) {
            copyVec(unitWork[unitNo].pos, pos);
            for (u32 i = 0; i < unitWork[unitNo].group.size(); i++) {
                EM_GROUP_INFO *p = it[i];

                copyVec(p->pos, pos);
                p->flag &= ~GROUP_POS_FREE;
                gameWaitDel(p, 1);
                for (int j = 0; j < p->infoNum; j++) {
                    cEmBase *em = (cEmBase *)p->info[j].em;

                    if (em) {
                        p->info[j].flag &= ~EM_INFO_ACTIVE;
                        if (!(p->info[j].flag & EM_INFO_NO_DEL)) {
                            em->Release();
                            em->deleteWepWork();
                        } else if (p->info[j].flag & EM_INFO_PL) {
                            cPl *pl = (cPl *)em;

                            for (int k = 0; k < cPl::WEP_MAX; k++) {
                                if (pl->plWep[k])
                                    pl->plWep[k]->Release();
                            }
                            pl->Release();
                            noDelDispOff(&p->info[j]);
                        } else {
                            noDelDispOff(&p->info[j]);
                        }
                    }
                }
                directGroupSet_Pos(p, pos, 0);
            }
        }
    }
}

/* Whether the name is that of an allied leader. */
int cEmGroupInfo::ckMikataBusyou(int nameId)
{
    return nameId >= NAME_ID_MIKATA_1 && nameId <= 36;
}

/* Whether the name is that of an enemy leader. */
int cEmGroupInfo::ckTekiBusyou(int nameId)
{
    if (nameId != -1 && nameId < 13)
        return 1;
    return 0;
}

/* Whether the name is that of an enemy leader who counts for MSG_BOSS_DIE_4 and _8. */
int cEmGroupInfo::ckNameTekiBusyou(int nameId)
{
    if (nameId != -1 && nameId < 10)
        return 1;
    return 0;
}

/* Marks on the map where a unit appears or disappears. */
int cEmGroupInfo::Set_MaviUnit(u32 unitNo, u8 on)
{
    VEC pos;
    u32 side;

    if (!getUnitPos_NaviMap(unitNo, pos, side))
        return 1;
    PointColor color = side ? POINT_COLOR_FRIEND : POINT_COLOR_ENEMY;
    if (on)
        Game.get_pRoom()->pCockpit->setMapGenerate(pos, color);
    else
        Game.get_pRoom()->pCockpit->setMapDelete(pos, color);
    return 0;
}

int cEmGroupInfo::Set_MaviBlink(u32 unitNo, u8 on)
{
    VEC pos;
    u32 side;

    if (unitNo >= MAP_NO_WALL)
        return 1;
    if (on) {
        if (!getUnitPos_NaviMap(unitNo, pos, side))
            return 1;
        PointColor color = side ? POINT_COLOR_FRIEND : POINT_COLOR_ENEMY;
        Game.get_pRoom()->pCockpit->setMapBlink(unitNo, pos, color);
    } else {
        Game.get_pRoom()->pCockpit->endMapBlink(unitNo);
    }
    return 0;
}

/* Shows a wall on the map, at the position of a model of the stage. */
int cEmGroupInfo::Set_MaviWall(u32 no, u8 on, bool blink)
{
    if (no >= 200)
        return 1;
    u32 mapNo = no + MAP_NO_WALL;
    if (on) {
        cScrSetMdl *mdl = pScrSetWork->mdl[no];

        Game.get_pRoom()->pCockpit->setMapWall(mapNo, mdl->pos, mdl->ang[1], blink);
    } else {
        Game.get_pRoom()->pCockpit->endMapWall(mapNo, blink);
    }
    return 0;
}

int cEmGroupInfo::Set_MaviWall_Pos(u32 no, u8 on, f32 *pos, f32 angle, bool blink)
{
    if (no >= 200)
        return 1;
    u32 mapNo = no + MAP_NO_WALL;
    if (on)
        Game.get_pRoom()->pCockpit->setMapWall(mapNo, pos, angle, blink);
    else
        Game.get_pRoom()->pCockpit->endMapWall(mapNo, blink);
    return 0;
}

int cEmGroupInfo::Set_MaviGoal(u32 no, f32 *pos, u8 on)
{
    if (no >= 250)
        return 1;
    u32 mapNo = no + MAP_NO_GOAL;
    if (on)
        Game.get_pRoom()->pCockpit->setMapGoal(mapNo, pos);
    else
        Game.get_pRoom()->pCockpit->endMapGoal(mapNo);
    return 0;
}

void cEmGroupInfo::set_EmInfo_KeyFlag(EM_INFO *info, u8 flag, u8 on)
{
    if (on)
        info->keyFlag |= flag;
    else
        info->keyFlag &= ~flag;
}

void cEmGroupInfo::set_EmInfo_KeyFlag_uniq(u32 emId, u8 flag, u8 on)
{
    set_EmInfo_KeyFlag(getEmGroup_Unique_em_id(emId), flag, on);
}

/* Whether the player is the target of this enemy. */
int cEmGroupInfo::is_Target_Pl(EM_INFO *info)
{
    if (!info->em)
        return 0;
    if (info->em->isEmDie())
        return 0;
    return *info->em->getEmBaseFlg() & EMBASEFLG_TARGET_PL;
}

void cEmGroupInfo::change_EmGroupInfoFlag(u32 unitNo, u32 flag)
{
    for (EM_GROUP_INFO **it = unitWork[unitNo].group.begin(); it != unitWork[unitNo].group.end(); it++)
        (*it)->flag |= flag;
}

int cEmGroupInfo::set_NotCallMsg(u32 emId, u8 on)
{
    EM_INFO *info = getEmGroup_Unique_em_id(emId);

    if (!info)
        return 1;
    if (on == 1)
        info->flag |= EM_INFO_NO_LAST_MSG;
    else
        info->flag &= ~EM_INFO_NO_LAST_MSG;
    return 0;
}

/* Puts a group into its cell of the grid. */
void cEmGroupInfo::setArray(EM_GROUP_INFO *p, int blockNo)
{
    block.add(p, blockNo);
}

void cEmGroupInfo::delArray(EM_GROUP_INFO *p, int blockNo)
{
    block.del(p, blockNo);
}

void cEmGroupInfo::set_NaviDraw_Unit(u32 unitNo, u8 flag, u8 on)
{
    if (on)
        unitWork[unitNo].naviDraw |= flag;
    else
        unitWork[unitNo].naviDraw &= ~flag;
}

int cEmGroupInfo::get_NaviDraw_Unit(u32 unitNo)
{
    if (!unitWork)
        return 0;
    return unitWork[unitNo].naviDraw;
}

int cEmGroupInfo::get_UnitPos(u32 unitNo, f32 *pos)
{
    copyVec(pos, unitWork[unitNo].pos);
    return 0;
}

/* Mitsuhide makes everybody panic for 15 seconds. */
void cEmGroupInfo::setKyoukouMituhide()
{
    kyoukouTime = 15 * 60;
    kyoukouSide = KYOUKOU_BOTH;
}

/* A unit panics for time frames. */
void cEmGroupInfo::setKyoukou(u32 unitNo, int time)
{
    unitWork[unitNo].kyoukouTime = time;
}

/* All units of one side, or of both, panic. */
void cEmGroupInfo::setKyoukouAll(s16 side, int time)
{
    if (time > 0) {
        bool both = side != SIDE_ENEMY && side != SIDE_FRIEND;

        for (u32 i = 0; i < unitNum; i++) {
            if (both || unitWork[i].data.side == side)
                setKyoukou(i, time);
        }
        kyoukouTime = time;
        kyoukouSide = side;
    }
}

void cEmGroupInfo::endKyoukou(u32 unitNo)
{
    unitWork[unitNo].kyoukouTime = 1;
}

void cEmGroupInfo::endKyoukouAll(s16 side)
{
    bool both = side != SIDE_ENEMY && side != SIDE_FRIEND;

    for (u32 i = 0; i < unitNum; i++) {
        if (both || unitWork[i].data.side == side)
            endKyoukou(i);
    }
    kyoukouSide = side;
    kyoukouTime = 1;
}

/* UNIT_SIDE of a unit, -1 = no unit. */
int cEmGroupInfo::getUnit_Teki_or_Mikata(u32 unitNo)
{
    if (!unitWork)
        return -1;
    if (unitNo == -1)
        return -1;
    return unitWork[unitNo].data.side;
}

int cEmGroupInfo::get_old_NaviDisp(u32 unitNo)
{
    return unitWork[unitNo].naviDispOld;
}

void cEmGroupInfo::set_Die_Time(u32 unitNo, int time)
{
    unitWork[unitNo].data.dieTime = time;
}

/* A message, followed by the reply to it. */
void cEmGroupInfo::send_Msg_Sp(u16 no, u16 nextNo)
{
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_RANDOM_VOICE) == 1)
        nextNo = GameRnd() % 10 + RoomBase::MSG_RANDOM;
    if (no == RoomBase::MSG_BOSS_DIE + NAME_ID_LORD)
        Scenario->set_WinCkMsg(nextNo);
    Game.get_pRoom()->pCockpit->sendMsg(no, nextNo, cCockpit::MSG_NONE);
}

void cEmGroupInfo::send_Msg_So(u16 no)
{
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_RANDOM_VOICE) == 1)
        no = GameRnd() % 10 + RoomBase::MSG_RANDOM;
    Game.get_pRoom()->pCockpit->sendMsg(no, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
}
