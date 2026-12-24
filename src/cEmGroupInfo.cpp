#include "cEmGroupInfo.h"
#include "include_asm.h"

#include "caplib.h"
#include "cCamera.h"
#include "cEm35.h"
#include "cEmBase.h"
#include "cEmCtrl.h"
#include "cEmWep.h"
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

#define SOURCE_FILE "D:/muhon/prog/cEmGroupInfo.cpp"

/* The distance of two places, without the height. */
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
    block.init(cMemory::HEAP_DEFAULT, BLOCK_NUM, BLOCK_NUM, 200.0f);
    memset(&geneUnit, 0, sizeof(geneUnit));
    for (int i = 0; i < NAME_MAX; i++)
        nameDead[i] = 0;
    feverTime = 0;
    feverCount = 0;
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
    field_0x004 = 0;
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
                EmCtrl.field_0xda4++;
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
        unitWork = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 319) UNIT_WORK[num];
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

int cEmGroupInfo::getBsyouLive(u32 no)
{
    return nameDead[no];
}

void cEmGroupInfo::startUnitDieTimer(u32 unitNo)
{
    unitWork->flag |= UNIT_DIE_TIMER;
}

void cEmGroupInfo::stopUnitDieTimer(u32 unitNo)
{
    unitWork->flag &= ~UNIT_DIE_TIMER;
}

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

cEmGroupInfo::UNIT_WORK *cEmGroupInfo::setUnitWork(u32 unitNo, _EM_UNIT_DATA &data)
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
    unitWork[unitNo].field_0x18 = -1;
    unitWork[unitNo].naviEffectOld = NAVI_EFFECT_NONE;
    unitWork[unitNo].naviEffect = NAVI_EFFECT_NONE;
    unitWork[unitNo].naviEffectIndex = 0xFF;
    unitWork[unitNo].naviEffectTime = 0;
    return &unitWork[unitNo];
}

/* How a unit is shown on the map. */
void cEmGroupInfo::setNaviMapEffect(u8 unitNo, u8 effect)
{
    /* FAKE: the compiler keeps the value for the cases; the test itself leaves no code */
    if (unitWork) {
    }
    switch (effect) {
    case NAVI_EFFECT_SHORT:
        unitWork[unitNo].naviEffect = NAVI_EFFECT_OFF;
        unitWork[unitNo].naviEffectTime = 180;
        break;
    case NAVI_EFFECT_OFF:
        unitWork[unitNo].naviEffect = NAVI_EFFECT_OFF;
        unitWork[unitNo].naviEffectTime = 0xFFFFFFFF;
        break;
    case NAVI_EFFECT_1:
    case NAVI_EFFECT_2:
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

void cEmGroupInfo::setFever()
{
    SndSE.seReq2D(EmCtrl.seBankNo, 201, 0);
    feverTime = 10;
    feverCount = 0;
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
        p->info[i].field_0x1e = 0;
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
    p->pos[1] = GetPosY(p->pos, 0x200000);
    p->leaderNo = 0;
    copyVec(camPos, CamWork.get_pos());
    p->angle = Muki_plus_y(p->pos, camPos, 0, 3.1415927f);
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
    p->pos[1] = GetPosY(p->pos, 0x200000);
    int blockNo = EmCtrl.getBlockNo(p->pos);
    pEmGroupInfo->block.add(p, blockNo);
    p->state = GROUP_WAIT;
    p->blockNo = blockNo + 1;
    return 0;
}

int cEmGroupInfo::directGroupSet_Pos(EM_GROUP_INFO *p, f32 *pos, s8 kind)
{
    copyVec(p->pos, pos);
    f32 y = GetPosY(p->pos, 0x200000);
    p->pos[1] = y;
    if (y == POS_Y_NONE) {
        if (kind == 1)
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
    UNIT_WORK *work;

    if (!unitWork || unitNo == -1)
        return 0;
    work = &unitWork[unitNo];
    if (!work->naviDisp)
        return 0;
    copyVec(pos, work->pos);
    side = work->data.side;
    return 1;
}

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

/* Whether this kind of soldier is always in memory. */
int cEmGroupInfo::defaultEnemyCk(u32 id, u32 side)
{
    if (side && id == 6)
        return 1;
    switch (id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        return 1;
    }
    return 0;
}

/* Whether this kind of soldier can fight harder for a while. */
int cEmGroupInfo::kyoukouEnemyCk(u32 id, u32 side)
{
    if (EmCtrl.ck_DemonArmy(side) == 1)
        return 0;
    if (side == SIDE_ENEMY)
        Game.get_pRoom();
    else
        Game.get_pRoom();
    switch (id) {
    case 4:
    case 6:
        return 1;
    case 0:
    case 1:
    case 2:
        return 1;
    }
    return 0;
}

/* The unit goes over to the other side. */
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
                    if (!defaultEnemyCk(EmCtrl.getEmSetEmId(p->info[i].nameId, p->groupId, data->side == 0, i), 0))
                        ok = 0;
                    if (!ok)
                        break;
                    int id = EmCtrl.getEmId(EmCtrl.getEmSetEmId(p->info[i].nameId, p->groupId, data->side == 0, i), data->side == 0);
                    if (!EmCtrl.ckCopyMotoWork((eEmId)id)) {
                        ok = 0;
                        break;
                    }
                    u32 no = id - 22;
                    if (!ObjLoad.ckMdbLoad(Em_load_data_tbl[no / 42][no % 42].mdbNo)) {
                        ok = 0;
                        break;
                    }
                }
                if (ok == 1) {
                    for (i = 0; i < p->infoNum; i++) {
                        if (data->side == SIDE_ENEMY) {
                            int setId = EmCtrl.getEmSetEmId(p->info[i].nameId, p->groupId, data->side == 0, i);
                            p->info[i].id = EmCtrl.getEmId(setId, data->side == 0);
                            p->emflg |= EMFLG_FRIEND;
                            p->emflg &= ~EMFLG_ENEMY;
                        } else {
                            int setId = EmCtrl.getEmSetEmId(p->info[i].nameId, p->groupId, data->side == 0, i);
                            p->info[i].id = EmCtrl.getEmId(setId, data->side == 0);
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
            data->side = data->side == 0;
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

/* A group from a place where groups are made goes out of the battle. */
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

/* Whether two squares of the stage are more than two apart. */
static inline int blockFarCk(int a, int b)
{
    int ax = a % cEmGroupInfo::BLOCK_NUM;
    int az = a / cEmGroupInfo::BLOCK_NUM;
    int bx = b % cEmGroupInfo::BLOCK_NUM;
    int bz = b / cEmGroupInfo::BLOCK_NUM;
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

/* Takes the groups that come near the camera out of the squares of the stage. */
void cEmGroupInfo::move_wait()
{
    VEC pos;
    EM_GROUP_INFO *p;
    int no;

    if (Game.get_pRoom()->startEvtFlag == 1)
        gameStart = 1;
    full = 0;
    copyVec(pos, CamWork.get_pos());
    int x = (int)(pos[0] / 200.0f);
    int z = (int)(pos[2] / 200.0f);
    int blockNo = EmCtrl.getBlockNo(pos);
    clipBlockNum = 0;
    for (int i = 0; i < 27; i++) {
        no = g_rScr->GetDrawBlockIndexByIndex(i, x, z);
        if (no > -1) {
            VEC center;
            int bx = no % BLOCK_NUM;
            int bz = no / BLOCK_NUM;

            center[0] = bx * 200.0f + 100.0f;
            center[1] = pos[1];
            center[2] = bz * 200.0f + 100.0f;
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
        /* It should have been j that counts. */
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
            if (gameStart == 0)
                return;
            p = next;
        }
    }
}

/* The square of the stage that a place is in. */
static inline int getPosBlockNo(f32 *pos, f32 blockSize)
{
    return (int)(pos[2] / blockSize) * cEmGroupInfo::BLOCK_NUM + (int)(pos[0] / blockSize);
}

/* Makes the models of the groups that the camera sees now; one enemy in each frame, all at once when the battle begins. */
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
    /* FAKE: the compiler does not treat it as a loop, so it was no `for` or `while` */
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
                cAD.HitCheck(hit, start, end, 0x2000, 0, 0, NULL, NULL);
                if (hit)
                    copyVec(pos, p->pos);
            } else {
                copyVec(pos, p->info[i].pos);
                ang[0] = 0;
                ang[1] = p->info[i].angle;
                ang[2] = 0;
                ang[3] = 1.0f;
                if (GetPosY(pos, 0x200000) == POS_Y_NONE)
                    copyVec(pos, p->pos);
            }
            if (p->info[i].flag & EM_INFO_NO_DEL) {
                if (p->info[i].flag & EM_INFO_PL) {
                    noDelDispOn(&p->info[i], pos, ang);
                    cPl *pl = (cPl *)p->info[i].em;
                    pl->Initialize();
                    pl->ShowSignal();
                    for (int j = 0; j < 10; j++) {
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
                    case ARMY_EM_ID(0, 26):
                    case ARMY_EM_ID(1, 26):
                    case ARMY_EM_ID(2, 26):
                    case ARMY_EM_ID(3, 26):
                    case ARMY_EM_ID(4, 26):
                    case ARMY_EM_ID(5, 26):
                    case ARMY_EM_ID(6, 26):
                    case ARMY_EM_ID(7, 26):
                    case ARMY_EM_ID(8, 26):
                    case ARMY_EM_ID(9, 26):
                    case ARMY_EM_ID(10, 26):
                    case ARMY_EM_ID(11, 26):
                    case ARMY_EM_ID(12, 26):
                    case ARMY_EM_ID(13, 26):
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
            if (p->info[i].field_0x1f == 1) {
                em->field_0x6f6 = 1;
                p->info[i].field_0x1f = 0;
            } else {
                em->field_0x6f6 = 0;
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
            if (p->info[i].flag & EM_INFO_EVENT)
                *em->getEmflg() |= EMFLG_EVENT;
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
            em->field_0x238 = p->info[i].priority;
            em->field_0x6f7 = p->info[i].field_0x1e;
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
                *p->info[i].em->getEmflg() |= EMFLG_ON_MAT;
            em->setBlockNo(getPosBlockNo(em->pos, 200.0f));
            EmCtrl.emArrayMovePushBack(em);
            em->ckCamDist();
            if (Game.get_pRoom()->startEvtFlag != 1) {
                if (p->unitNo != -1 && kyoukouEnemyCk(p->info[i].em->getEmType(), p->unit->data.side) == 1) {
                    if (unitWork)
                        p->info[i].em->setKyoukou(unitWork[p->unitNo].kyoukouTime);
                }
                if ((p->info[i].flag & EM_INFO_BOSS) && unitWork[p->unitNo].data.dieTime != -1) {
                    if (unitWork[p->unitNo].data.dieTime < 45 * 60) {
                        Game.get_pRoom()->get_pCockpit()->sendMsg(579, msgNo[3] + 580, 0xFFFF);
                        msgNo[3]++;
                        if (msgNo[3] >= 3)
                            msgNo[3] = 0;
                    }
                    if (getNaviMapEffect(p->unitNo) == NAVI_EFFECT_OFF)
                        pEmGroupInfo->setNaviMapEffect(p->unitNo, NAVI_EFFECT_NONE);
                    unitWork[p->unitNo].data.dieTime = -1;
                }
            }
            p->info[i].flag |= EM_INFO_ACTIVE;
            if (!(p->info[i].flag & EM_INFO_PL)) {
                if (p->unit) {
                    if (p->unit->data.side == SIDE_FRIEND) {
                        if (p->info[i].nameId != -1)
                            em->setLifeBarType(5);
                        else
                            em->setLifeBarType(0);
                    } else {
                        if (p->info[i].nameId != -1)
                            em->setLifeBarType(2);
                        else
                            em->setLifeBarType(1);
                    }
                } else {
                    em->setLifeBarType(1);
                }
            } else {
                ((cPl *)em)->setEmPlAtkTblNo(p->info[i].atkTblNo);
            }
            if (*em->getEmflg() & 0x4000)
                em->setLifeBarType(0);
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

/* Makes the models of a whole group for an event. */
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
                for (int j = 0; j < 10; j++) {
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
        em->SetAlpha(0x80);
        em->field_0x238 = p->info[i].priority;
        p->info[i].em = em;
        em->setHp(p->info[i].initHp);
        p->info[i].em->setHpNoInit(p->info[i].hp);
        *p->info[i].em->getEmflg() |= p->emflg;
        if (p->info[i].nameId != -1)
            *p->info[i].em->getEmflg() |= EMFLG_ON_MAT;
        em->setBlockNo(getPosBlockNo(em->pos, 200.0f));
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
            for (int j = 0; j < 10; j++) {
                if (pl->plWep[j])
                    pl->plWep[j]->Main();
            }
        }
    }
}

/* The event is over: takes the models of evtEmWorkCreate_Unique_em_id away again. */
void cEmGroupInfo::evtEmWorkReset_Unique_em_id(u32 emId)
{
    EM_GROUP_INFO *p = pEmGroupInfo->getEmGroupInfo_Unique_em_id(emId);

    for (u32 i = 0; i < p->infoNum; i++) {
        if (p->info[i].flag & EM_INFO_NO_DEL) {
            if (p->info[i].flag & EM_INFO_PL) {
                cPl *pl = (cPl *)p->info[i].em;

                for (int j = 0; j < 10; j++) {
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
                if (em->getWorkType() == 0) {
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

/* The groups whose models are in memory: who is beaten, what their leaders say, and which models are no longer needed. */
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
                        if (!(p->info[i].flag & EM_INFO_ANGRY)) {
                            unitWork[p->unitNo].kyoukouTime = 3600;
                            for (EM_GROUP_INFO **it = unitWork[p->unitNo].group.begin(); it != unitWork[p->unitNo].group.end(); it++) {
                                EM_GROUP_INFO *g = *it;

                                /* The members of p, not those of g. */
                                for (int j = 0; j < 5; j++) {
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
                                        for (int k = 0; k < 5; k++) {
                                            if (g.info[k].em && kyoukouEnemyCk(g.info[k].em->emType, g.unit->data.side) == 1)
                                                g.info[k].em->setKyoukou(3600);
                                        }
                                        g.flag |= GROUP_REMOVE;
                                        break;
                                    }
                                }
                            }
                            p->info[i].flag |= EM_INFO_ANGRY;
                        }
                        if (!(p->info[i].flag & EM_INFO_NO_LAST_MSG)) {
                            int speaker = 0xFFFF;
                            u32 who;

                            if (p->info[i].flag & EM_INFO_PL) {
                                speaker = p->info[i].nameId + 90;
                            } else if (p->info[i].nameId < 10) {
                                switch (soldierMsgNo) {
                                case 5:
                                    if (nameDead[1]) {
                                        speaker = 22;
                                    } else {
                                        who = (GameRnd() & 1) + 20;
                                        speaker = soldierMsgNo * 2 + who;
                                    }
                                    break;
                                case 6:
                                    if (nameDead[2]) {
                                        speaker = 24;
                                    } else {
                                        who = (GameRnd() & 1) + 20;
                                        speaker = soldierMsgNo * 2 + who;
                                    }
                                    break;
                                default:
                                    who = (GameRnd() & 1) + 20;
                                    speaker = soldierMsgNo * 2 + who;
                                    break;
                                }
                                soldierMsgNo++;
                                if (soldierMsgNo >= 8)
                                    soldierMsgNo = 0;
                            }
                            if (!(p->info[i].noMsg & 1)) {
                                if (ckSouDaiSyou(p->unitNo)) {
                                    Game.get_pRoom()->pCockpit->clearMsg();
                                    Game.get_pRoom()->pCockpit->setFinishMsg(p->info[i].nameId + 360);
                                }
                                send_Msg_Sp(p->info[i].nameId + 360, speaker);
                            }
                        }
                        if (!Flg_ck(Sys.roomFlag, ROOM_FLAG_BOSS_DIE) && unitWork[p->unitNo].data.side == SIDE_ENEMY) {
                            if (pEmGroupInfo->ckNameTekiBusyou(p->info[i].nameId)) {
                                EmCtrl.nameEmDieNum++;
                                if (EmCtrl.nameEmDieNum == 4)
                                    Game.get_pRoom()->pCockpit->sendMsg(140, 0xFFFF, 0xFFFF);
                                if (EmCtrl.nameEmDieNum == 8)
                                    Game.get_pRoom()->pCockpit->sendMsg(141, 0xFFFF, 0xFFFF);
                            }
                        }
                    } else if (ckMikataBusyou(p->info[i].nameId)) {
                        if (!(p->info[i].noMsg & 1) && !(p->info[i].flag & EM_INFO_NO_DIE_MSG)) {
                            Game.get_pRoom()->pCockpit->sendMsg(569, msgNo[2] + 570, 0xFFFF);
                            msgNo[2]++;
                            if (msgNo[2] >= 3)
                                msgNo[2] = 0;
                        }
                        setFever();
                    }
                    if (p->info[i].nameId != -1) {
                        SndSE.seReq2D(EmCtrl.seBankNo, 207, 0);
                        if (p->unit->data.side == SIDE_ENEMY)
                            EmCtrl.bossDieNum++;
                    }
                    pEmGroupInfo->unitNaviMapDispSet(p->unitNo, 0, 1);
                    if (p->info[i].nameId != -1)
                        nameDead[p->info[i].nameId] = 1;
                    p->info[i].flag &= ~EM_INFO_BOSS;
                    /* A unit without a leader can come over. */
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
                            pEmGroupInfo->setNaviMapEffect(unitWork[p->unitNo].data.turnUnit[j] - 1, NAVI_EFFECT_1);
                            break;
                        }
                    }
                }
            } else {
                if ((p->info[i].flag & EM_INFO_BOSS) && unitWork[p->unitNo].rootState != UNIT_WALK)
                    copyVec(unitWork[p->unitNo].pos, p->info[i].em->pos);
                if ((p->info[i].flag & EM_INFO_BOSS) && p->info[i].nameId != -1 && Game.get_pRoom()->startEvtFlag != 1) {
                    if (EmCtrl.dmEmTime && EmCtrl.dmEmId == p->info[i].emId && p->info[i].id != 620 &&
                        unitWork[p->unitNo].data.side == SIDE_ENEMY)
                        Game.get_pRoom()->pCockpit->setBossGauge(p->info[i].em);
                    if (!Flg_ck(Sys.stopFlag, STOP_MESSAGE_2) && !Flg_ck(Sys.roomFlag, ROOM_FLAG_BOSS_DIE) &&
                        (*p->info[i].em->getEmBaseFlg() & EMBASEFLG_TARGET_PL) && p->info[i].em->camDist < 200.0f &&
                        !(p->info[i].flag & EM_INFO_EVENT_WAIT)) {
                        u32 talkTime;

                        if (ckTekiBusyou(p->info[i].nameId)) {
                            if (!(p->flag & GROUP_BATTLE_MSG)) {
                                p->flag |= GROUP_BATTLE_MSG;
                                Scenario->call_Msg(p->info[i].nameId + 520, 1);
                            }
                            if (p->info[i].em->getHp() < p->info[i].em->getInitHp() / 3 && !(p->flag & GROUP_LIFE_MSG)) {
                                p->flag |= GROUP_LIFE_MSG;
                                Scenario->call_Msg(p->info[i].nameId + 590, 1);
                            }
                        }
                        if (!(p->info[i].flag & EM_INFO_PL)) {
                            talkTime = 600;
                            if (unitWork[p->unitNo].data.side == SIDE_ENEMY) {
                                u32 time = 60;

                                switch (Game.GetRealDifficulty()) {
                                case 0:
                                    break;
                                case 1:
                                    time = 30;
                                    break;
                                case 2:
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
                            !Game.get_pRoom()->pCockpit->isMsgStacked(0xFFFF)) {
                            if (p->info[i].talkNo < 10 && p->info[i].talkCount < 2) {
                                int said = 0;

                                switch (p->firstTalk) {
                                case 0:
                                    if (p->info[i].talkNo == 0) {
                                        Scenario->call_Msg(p->info[i].nameId * 2 + 460, 1);
                                        p->firstTalk++;
                                        said = 1;
                                    }
                                    break;
                                case 1:
                                    if (p->info[i].talkNo != 0) {
                                        Scenario->call_Msg(p->info[i].nameId * 2 + 461, 1);
                                        p->firstTalk++;
                                        said = 1;
                                    }
                                    break;
                                }
                                if (!said) {
                                    Scenario->call_Msg(700 + p->info[i].nameId * 10 + p->info[i].talkNo, 1);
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
            if (p->info[0].id == 612 && !p->info[0].em->isEmDie()) {
                geneWarpTime++;
                if (geneWarpTime > 720 && pEmGroupInfo->enemyGeneWarp(p)) {
                    if ((u8)Game.get_roomNo() == 6 && !Game.get_pRoom()->pCockpit->isMsgStacked(220))
                        Game.get_pRoom()->get_pCockpit()->sendMsg(220, GameRnd() % 5 + 208, 0xFFFF);
                }
            } else {
                delAct(p);
            }
        } else {
            if (p->info[0].id == 612)
                geneWarpTime = 0;
            for (u32 i = 0; i < p->infoNum; i++)
                enemyDraw(&p->info[i]);
        }
    }
}

INCLUDE_ASM(enemyRndSet__12cEmGroupInfoUi);

INCLUDE_ASM(enemyGeneWarp__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(noDelDispOff__12cEmGroupInfoPQ212cEmGroupInfo7EM_INFO);

INCLUDE_ASM(noDelDispOn__12cEmGroupInfoPQ212cEmGroupInfo7EM_INFOPfT2);

INCLUDE_ASM(delAct__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(memCk__12cEmGroupInfo);

INCLUDE_ASM(allGameWaitDel__12cEmGroupInfo);

INCLUDE_ASM(gameWaitDel__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFOUc);

INCLUDE_ASM(enemyDraw__12cEmGroupInfoPQ212cEmGroupInfo7EM_INFO);

INCLUDE_ASM(AddEmGroupInfo_act__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(ckEmGroupInfo_act_wait__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFOUi);

INCLUDE_ASM(AddEmGroupInfo_act_wait__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(AddEmGroupInfo_die__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(DelEmGroupInfo_die__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(DelEmGroupInfo_wait__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(DelEmGroupInfo_act__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(DelEmGroupInfo_act_wait__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(Event_RootStart_uniq__12cEmGroupInfoUiUiUcf);

INCLUDE_ASM(Event_RootStart_Unit__12cEmGroupInfoUiUiUcf);

INCLUDE_ASM(set_RootUnitArray__12cEmGroupInfoPQ212cEmGroupInfo12EM_UNIT_MOVE);

INCLUDE_ASM(Event_RootCancel_uniq__12cEmGroupInfoUi);

INCLUDE_ASM(Event_RootCancel_Unit__12cEmGroupInfoUi);

INCLUDE_ASM(check_RootTarget__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(RootMove_ClipOut__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(setOkRange__12cEmGroupInfoUif);

INCLUDE_ASM(Check_TargetRng__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(unitNaviMatpMove__12cEmGroupInfo);

INCLUDE_ASM(move_EvtRoot__12cEmGroupInfo);

INCLUDE_ASM(move_RootUnitArray__12cEmGroupInfo);

INCLUDE_ASM(get_EvtRootNearPoint__12cEmGroupInfoPfP14UNIT_ROOT_DATARUs);

INCLUDE_ASM(check_PointRange_Out__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFOf);

INCLUDE_ASM(check_PointRange_In__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFOf);

INCLUDE_ASM(check_NearPointRootData__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(Set_GoalRoot_ClipOut__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(Set_GoalRoot_ClipIn__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFO);

INCLUDE_ASM(check_ClipIn__12cEmGroupInfoPf);

INCLUDE_ASM(check_MoveArrayIn__12cEmGroupInfoPf);

INCLUDE_ASM(Group_warp_uniq__12cEmGroupInfoUiPf);

INCLUDE_ASM(Group_warp_Group__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFOPf);

INCLUDE_ASM(Unit_warp_uniq__12cEmGroupInfoUiPf);

INCLUDE_ASM(Unit_warp_Unit__12cEmGroupInfoUiPf);

INCLUDE_ASM(ckMikataBusyou__12cEmGroupInfoi);

INCLUDE_ASM(ckTekiBusyou__12cEmGroupInfoi);

INCLUDE_ASM(ckNameTekiBusyou__12cEmGroupInfoi);

INCLUDE_ASM(Set_MaviUnit__12cEmGroupInfoUiUc);

INCLUDE_ASM(Set_MaviBlink__12cEmGroupInfoUiUc);

INCLUDE_ASM(Set_MaviWall__12cEmGroupInfoUiUcb);

INCLUDE_ASM(Set_MaviWall_Pos__12cEmGroupInfoUiUcPffb);

INCLUDE_ASM(Set_MaviGoal__12cEmGroupInfoUiPfUc);

INCLUDE_ASM(set_EmInfo_KeyFlag__12cEmGroupInfoPQ212cEmGroupInfo7EM_INFOUcUc);

INCLUDE_ASM(set_EmInfo_KeyFlag_uniq__12cEmGroupInfoUiUcUc);

INCLUDE_ASM(is_Target_Pl__12cEmGroupInfoPQ212cEmGroupInfo7EM_INFO);

INCLUDE_ASM(change_EmGroupInfoFlag__12cEmGroupInfoUiUi);

INCLUDE_ASM(set_NotCallMsg__12cEmGroupInfoUiUc);

INCLUDE_ASM(setArray__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFOi);

INCLUDE_ASM(delArray__12cEmGroupInfoPQ212cEmGroupInfo13EM_GROUP_INFOi);

INCLUDE_ASM(set_NaviDraw_Unit__12cEmGroupInfoUiUcUc);

INCLUDE_ASM(get_NaviDraw_Unit__12cEmGroupInfoUi);

INCLUDE_ASM(get_UnitPos__12cEmGroupInfoUiPf);

INCLUDE_ASM(setKyoukouMituhide__12cEmGroupInfo);

INCLUDE_ASM(setKyoukou__12cEmGroupInfoUii);

INCLUDE_ASM(setKyoukouAll__12cEmGroupInfosi);

INCLUDE_ASM(endKyoukou__12cEmGroupInfoUi);

INCLUDE_ASM(endKyoukouAll__12cEmGroupInfos);

INCLUDE_ASM(getUnit_Teki_or_Mikata__12cEmGroupInfoUi);

INCLUDE_ASM(get_old_NaviDisp__12cEmGroupInfoUi);

INCLUDE_ASM(set_Die_Time__12cEmGroupInfoUii);

INCLUDE_ASM(send_Msg_Sp__12cEmGroupInfoUsUs);

INCLUDE_ASM(send_Msg_So__12cEmGroupInfoUs);
