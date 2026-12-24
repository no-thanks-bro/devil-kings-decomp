#include "cEmGroupInfo.h"
#include "include_asm.h"

#include "caplib.h"
#include "cCamera.h"
#include "cEm35.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cObjLoad.h"
#include "cPl.h"
#include "cScroll.h"
#include "cSndSE.h"
#include "em_sub.h"
#include "global.h"
#include "libc.h"
#include "main.h"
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
    field_0x04c = 0;
    groupUseNum = 0;
    groupNum = 0;
    group = NULL;
    field_0x940 = GameRnd() & 7;
    field_0x994 = 0;
    enemyRndSetOn = 0;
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

INCLUDE_ASM(setNaviMapEffect__12cEmGroupInfoUcUc);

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
        pl->atkTblNo = tblNo;
        pl->setNowAct(0, pl->atkTbl[tblNo]);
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

INCLUDE_ASM(move_wait__12cEmGroupInfo);

INCLUDE_ASM(move_act_wait__12cEmGroupInfo);

INCLUDE_ASM(evtEmWorkCreate_Unique_em_id__12cEmGroupInfoUi);

INCLUDE_ASM(evtEmWorkReset_Unique_em_id__12cEmGroupInfoUi);

INCLUDE_ASM(move_act__12cEmGroupInfo);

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
