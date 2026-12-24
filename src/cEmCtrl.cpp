#include "cEnemy.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "cCamera.h"
#include "cComboRewardCtrl.h"
#include "cEm35.h"
#include "cEmBase.h"
#include "cEmGroupInfo.h"
#include "cEmWep.h"
#include "cGame.h"
#include "cMemory.h"
#include "cObjLoad.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cPlWep.h"
#include "cPlMain.h"
#include "cRoom.h"
#include "cTobiCtrl.h"
#include "em_sub.h"
#include "hdd.h"
#include "include_asm.h"
#include "libc.h"
#include "main.h"
#include "stdio.h"

#define SOURCE_FILE "D:/muhon/prog/cEmCtrl.cpp"

enum
{
    FILE_EM_PARAM = 0x1530,   /* the strength of the enemies */
    FILE_EM_SET_TOP = 0x1531, /* the units of each battle */
    GROUP_FREE_NUM = 25,      /* groups for enemies that come later */
    EM_WEP_MAX = 0x75,
    PARTS_WORK_SIZE = 0x290  /* a place in HEAP_PARTS */
};

/* Takes an object out of its place in one of the heaps for objects of the same size. */
#define DELETE_WORK(work, kind, line)                                \
    {                                                                \
        Memory.set_heapKindCheckFlag(1);                             \
        Memory.freeHeapKindCheck(work, kind, 0, SOURCE_FILE, line);  \
        Memory.set_heapKindCheckFlag(0);                             \
        delete work;                                                 \
    }

/* A kind of soldier in each of the 14 armies. */
#define CASE_ZAKO(kind)                                 \
    case EM_ID_ZAKO_TOP + (kind):                       \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM + (kind):      \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 2 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 3 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 4 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 5 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 6 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 7 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 8 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 9 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 10 + (kind): \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 11 + (kind): \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 12 + (kind): \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 13 + (kind)

SET_YARARE *cEmCtrl::crateSetYarare(int hp, u32 kind)
{
    setYarare[setYarareNum].on = 1;
    setYarare[setYarareNum].kind = kind;
    setYarare[setYarareNum].hp = hp;
    setYarare[setYarareNum].wait = 0;
    setYarare[setYarareNum].hit = 0;
    setYarare[setYarareNum].yarare = NULL;
    return &setYarare[setYarareNum++];
}

void SET_YARARE::createYarareAtWork(f32 x, f32 y, f32 z, f32 r)
{
    cYarare *work = EmCtrl.getYarareWork();

    if (work) {
        work->setYarareParam(0xFF, 0, x, y, z, r);
        work->setYarareToSetYarare(*this);
    }
}

void SET_YARARE::freeYarareAtWork()
{
    cYarare *next = yarare;

    while (next) {
        cYarare *work = next;
        next = next->next;
        work->next = NULL;
        EmCtrl.freeYarareWork(work);
    }
    yarare = NULL;
}

static inline int getEmNum(int groupId)
{
    return Group_id_tbl[groupId].emNum;
}

/* Looks up which characters the file of this battle has, and counts its groups. */
void cEmCtrl::getEmPlId(u8, u8 setNo)
{
    int i;
    int j;

    groupNumMax = 0;
    if (Game.GetRealDifficulty() == 2)
        emTypeConv = EM_TYPE_CONV_HARD;
    else
        emTypeConv = EM_TYPE_CONV_NONE;
    for (i = 0; i < EM_PL_MAX; i++)
        emPl[i].id = -1;
    EM_SET_DATA *data = (EM_SET_DATA *)FileReadAlloc(FILE_EM_SET_TOP + setNo, cMemory::HEAP_DEFAULT, NULL);
    if (data) {
        int unitNum = data->unitNum;
        _EM_GROUP_DATA *set = (_EM_GROUP_DATA *)(data + 1);
        int num = 0;
        int groupNum = 0;
        for (i = 0; i < unitNum; i++) {
            _EM_UNIT_DATA *unit = (_EM_UNIT_DATA *)set;
            set = (_EM_GROUP_DATA *)(unit + 1);
            groupNum += unit->groupNum;
            for (j = 0; j < unit->groupNum; j++) {
                for (int k = 0; k < getEmNum(set->groupId); k++) {
                    int id = getEmSetEmId(set->nameId[k], set->groupId, unit->side, k);
                    id = EmCtrl.getEmId(id, unit->side);
                    if ((u32)(id - EM_ID_PL_TOP) < EM_ID_PL_NUM) {
                        u16 plKind = id - EM_ID_PL_TOP;
                        u8 wepKind = EmWepTbl[Game.GetRealDifficulty()].wepKind;
                        emPl[num].id = id;
                        emPl[num].emId = set->emId[k];
                        emPl[num].plKind = plKind;
                        emPl[num].wepKind = wepKind;
                        emPl[num].wepLevel = EmWepTbl[Game.GetRealDifficulty()].wepLevel;
                        num++;
                    }
                }
                set++;
            }
        }
        Memory.freeHeap(data, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1051);
        groupNumMax = groupNum + GROUP_FREE_NUM;
    }
}

int cEmCtrl::convEmType(u32 id, u32 conv)
{
    switch (conv) {
    case 0:
        return id;
    case 1:
        switch (id) {
        case 0:
            id = 8;
            break;
        case 1:
            id = 9;
            break;
        case 5:
            id = 14;
            break;
        case 6:
            id = 7;
            break;
        case 8:
            id = 14;
            break;
        case 9:
            id = 15;
            break;
        case 28:
            break;
        }
        return id;
    case 2:
        switch (id) {
        case 0:
            id = 6;
            break;
        case 1:
            id = 6;
            break;
        case 5:
            id = 7;
            break;
        case 6:
            id = 7;
            break;
        case 8:
            id = 7;
            break;
        case 9:
            id = 7;
            break;
        case 10:
            id = 7;
            break;
        case 11:
            id = 7;
            break;
        case 12:
            id = 7;
            break;
        case 13:
            id = 7;
            break;
        case 14:
            id = 7;
            break;
        case 15:
            id = 7;
            break;
        }
        return id;
    case 3:
        switch (id) {
        case 0:
            id = 22;
            break;
        case 1:
            id = 22;
            break;
        }
        return id;
    case 4:
        switch (id) {
        case 0:
            id = 16;
            break;
        case 1:
            id = 16;
            break;
        }
        return id;
    case 5:
        switch (id) {
        case 0:
            id = 20;
            break;
        case 1:
            id = 20;
            break;
        }
        return id;
    case 6:
        switch (id) {
        case 0:
            id = 19;
            break;
        case 1:
            id = 19;
            break;
        }
        return id;
    case 7:
        switch (id) {
        case 0:
            id = 23;
            break;
        case 1:
            id = 23;
            break;
        }
        return id;
    case 8:
        switch (id) {
        case 0:
            id = 2;
            break;
        case 1:
            id = 2;
            break;
        }
        return id;
    case 9:
        switch (id) {
        case 0:
            id = 25;
            break;
        case 1:
            id = 25;
            break;
        }
        return id;
    case 10:
        switch (id) {
        case 0:
            id = 26;
            break;
        case 1:
            id = 26;
            break;
        }
        return id;
    }
    return id;
}

/* Which soldier the member no of a group is, for getEmId(). */
int cEmCtrl::getEmSetEmId(s16 nameId, u32 groupId, u32 side, u32 no)
{
    int id;

    if (nameId == 24)
        id = 300;
    else if (nameId == 25)
        id = 301;
    else
        id = Group_id_tbl[groupId].emId[no];
    if (side == cEmGroupInfo::SIDE_ENEMY)
        id = convEmType(id, emTypeConv);
    return id;
}

/* Makes the units, groups and members of a battle from its file and loads the models they need. */
void cEmCtrl::EmSetDataLoad(u8, u8 setNo)
{
    VEC v;
    int i;
    int j;
    cEmGroupInfo::EM_GROUP_INFO *group;

    pEmGroupInfo->groupNum = groupNumMax;
    pEmGroupInfo->createGroupInfoAll(groupNumMax);
    em_param_load();
    initFirstCreate_PlTama();
    EM_SET_DATA *data = (EM_SET_DATA *)FileReadAlloc(FILE_EM_SET_TOP + setNo, cMemory::HEAP_DEFAULT, NULL);
    if (!data) {
        v[0] = 1400.0f;
        v[1] = 0;
        v[2] = 1200.0f;
        v[3] = 1.0f;
        Game.get_pRoom()->set_startPlPos(v);
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[3] = 1.0f;
        Game.get_pRoom()->set_startPlAng(v);
    } else {
        v[0] = data->plPos[0];
        v[1] = data->plPos[1];
        v[2] = data->plPos[2];
        v[3] = 1.0f;
        Game.get_pRoom()->set_startPlPos(v);
        v[0] = 0;
        v[1] = data->plAngle;
        v[2] = 0;
        v[3] = 1.0f;
        Game.get_pRoom()->set_startPlAng(v);
    }
    EmCtrl.EmDataLoad(Game.get_playerNo());
    if (Game.get_plWepSet()->id[0] != 0xFFFF)
        EmCtrl.EmDataLoad(Game.get_plWepSet()->id[0]);
    if (Game.get_plWepSet()->id[1] != 0xFFFF)
        EmCtrl.EmDataLoad(Game.get_plWepSet()->id[1]);
    PlCtrl.loadExtWep((eEmId)Game.get_playerNo(), Game.get_ryuhaNo(0), Game.get_ryuhaNo(1), Game.get_plWepNo());
    EmDefaultEmWepLoad();
    if (!data) {
        yarareWorkNum = 92;
        yarareWork = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1423) cYarare[92];
        obaSubWorkNum = 72;
        obaSubWork = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1428) OBA_SUB[72];
    } else {
        int unitNum = data->unitNum;
        _EM_GROUP_DATA *set = (_EM_GROUP_DATA *)(data + 1);
        pEmGroupInfo->createUnitWork(50);
        initFirstCreate();
        for (i = 0; i < unitNum; i++) {
            _EM_UNIT_DATA *unit = (_EM_UNIT_DATA *)set;
            cEmGroupInfo::EM_UNIT_MOVE *work = pEmGroupInfo->setUnitWork(unit->unitNo, *unit);
            int bossSet = 0;
            int naviDisp = 1;
            set = (_EM_GROUP_DATA *)(unit + 1);
            for (j = 0; j < unit->groupNum; j++) {
                group = pEmGroupInfo->createGroupInfo();
                pEmGroupInfo->addUnit(group, unit->unitNo);
                group->infoNum = Group_id_tbl[set->groupId].emNum;
                group->emflg = set->emflg;
                group->groupId = set->groupId;
                group->formation = set->formation;
                if (unit->side == cEmGroupInfo::SIDE_ENEMY)
                    group->emflg |= EMFLG_ENEMY;
                else
                    group->emflg |= EMFLG_FRIEND;
                for (int k = 0; k < group->infoNum; k++) {
                    f32 rate = 1.0f;
                    group->info[k].nameId = set->nameId[k];
                    int id = getEmSetEmId(group->info[k].nameId, set->groupId, unit->side, k);
                    group->info[k].id = EmCtrl.getEmId(id, unit->side);
                    group->info[k].itemTblNo = set->itemTblNo[k];
                    group->info[k].priority = set->priority[k];
                    group->info[k].emId = set->emId[k];
                    if (group->info[k].nameId != -1)
                        rate = 1.5f;
                    if (group->info[k].nameId != -1)
                        group->info[k].flag |= 0x4000;
                    group->info[k].initHp = (int)(retLife(id) * rate);
                    group->info[k].hp = (int)(retLife(id) * rate);
                    group->info[k].flag = 0;
                    group->info[k].field_0x1f = 1;
                    group->info[k].noMsg = 0;
                    if (!bossSet) {
                        group->info[k].unitBoss = 1;
                        group->info[k].flag = cEmGroupInfo::EM_INFO_BOSS;
                        if (group->info[k].nameId == -1)
                            naviDisp = 0;
                        else if (group->info[k].nameId == 0)
                            group->unit->flag |= 1;
                        else
                            group->unit->flag &= ~1;
                        if (pEmGroupInfo->ckNameTekiBusyou(group->info[k].nameId))
                            nameTekiNum++;
                        if (unit->side == cEmGroupInfo::SIDE_ENEMY && group->info[k].nameId != -1)
                            tekiBossNum++;
                        bossSet = 1;
                        work->pos[0] = set->pos[0];
                        work->pos[1] = set->pos[1];
                        work->pos[2] = set->pos[2];
                        work->pos[3] = 1.0f;
                    }
                    if (set->umaOn[k])
                        group->info[k].umaEmId = set->umaEmId[k];
                    else
                        group->info[k].umaEmId = -1;
                    if ((u32)(group->info[k].id - EM_ID_UMA00) < 2) {
                        group->flag |= cEmGroupInfo::GROUP_FORCE;
                        group->info[k].flag |= 0x4000;
                        uma[umaNum].emId = group->info[k].emId;
                        uma[umaNum].id = group->info[k].id;
                        uma[umaNum].group = group;
                        uma[umaNum].infoNo = k;
                        umaNum++;
                    }
                    if ((u32)(group->info[k].id - EM_ID_PL_TOP) < EM_ID_PL_NUM) {
                        group->flag |= cEmGroupInfo::GROUP_FORCE;
                        group->info[k].flag |= cEmGroupInfo::EM_INFO_PL;
                        eEmId plId = (eEmId)group->info[k].id;
                        EmCtrl.EmDataLoad(plId);
                        u16 plKind = plId - EM_ID_PL_TOP;
                        u8 wepKind = EmWepTbl[Game.GetRealDifficulty()].wepKind;
                        actGroup[actGroupNum] = group;
                        actGroupNum++;
                        if (PlSelWepTbl[plKind][wepKind][0] != 0xFFFF)
                            EmCtrl.EmDataLoad(PlSelWepTbl[plKind][wepKind][0]);
                        if (PlSelWepTbl[plKind][wepKind][1] != 0xFFFF)
                            EmCtrl.EmDataLoad(PlSelWepTbl[plKind][wepKind][1]);
                        PlCtrl.loadExtWep(plId, EmPlRyuhaSelTbl[plKind][0], EmPlRyuhaSelTbl[plKind][1], EmWepTbl[Game.GetRealDifficulty()].wepKind);
                    } else {
                        EmCtrl.EmDataLoad(group->info[k].id);
                        setFirstCreate((eEmId)group->info[k].id);
                    }
                }
                group->leaderNo = 0;
                group->pos[0] = set->pos[0];
                group->pos[1] = set->pos[1];
                group->pos[2] = set->pos[2];
                group->pos[3] = 1.0f;
                group->angle = set->angle;
                group->blockNo = 0;
                set++;
                int blockNo = EmCtrl.getBlockNo(group->pos);
                pEmGroupInfo->setArray(group, blockNo);
                group->blockNo = blockNo + 1;
            }
            if (unit->noDisp == 0 && naviDisp == 1)
                pEmGroupInfo->unitNaviMapDispSet(unit->unitNo, 1, 0);
            else
                pEmGroupInfo->unitNaviMapDispSet(unit->unitNo, 0, 0);
            if (unit->noDisp == 0)
                pEmGroupInfo->unitDispSet(unit->unitNo, 1);
            else
                pEmGroupInfo->unitDispSet(unit->unitNo, 0);
        }
        for (i = 0; i < GROUP_FREE_NUM; i++) {
            group = pEmGroupInfo->createGroupInfo();
            group->blockNo = 0;
            pEmGroupInfo->AddEmGroupInfo_die(group);
        }
        Memory.freeHeap(data, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1793);
        yarareWorkNum = 87;
        yarareWork = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1802) cYarare[87];
        obaSubWorkNum = 67;
        obaSubWork = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1807) OBA_SUB[67];
        seBankNo = Game.get_pRoom()->get_emComBankNo();
        dmSeBankNo = Game.get_pRoom()->get_plComBankNo();
    }
}

INCLUDE_ASM(em_param_load__7cEmCtrl);

void cEmCtrl::Em_release()
{
    Em_work_relase();
    setYarareNum = 0;
    for (int i = 0; i < SET_YARARE_MAX; i++) {
        setYarare[i].freeYarareAtWork();
        setYarare[i].on = 0;
    }
    EmCtrl.emArrayClear();
    EmCtrl.efmArrayClear();
    Memory.set_heapKindCheckFlag(0);
    delete[] yarareWork;
    Memory.set_heapKindCheckFlag(0);
    delete[] obaSubWork;
    for (int i = 0; i < epTexDataNum - epTexNoFreeNum; i++)
        Memory.freeHeap(epTexData[i], cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1900);
    if (zakoOrigin) {
        Memory.set_heapKindCheckFlag(0);
        delete[] zakoOrigin;
        zakoOrigin = NULL;
    }
    zakoOriginNum = 0;
    if (wepOrigin) {
        Memory.set_heapKindCheckFlag(0);
        delete[] wepOrigin;
        wepOrigin = NULL;
    }
    wepOriginNum = 0;
}

void cEmCtrl::Em_work_relase()
{
    cEnemyHuman *em = EmCtrl.emArrayMoveBegin();

    while (em) {
        cEnemyHuman *next = em->next;
        if (!em->check_EmPl()) {
            em->Release();
            ((cEmBase *)em)->deleteWepWork();
            DELETE_WORK(em, cMemory::HEAP_ENEMY, 1942);
        }
        em = next;
    }
    for (u32 i = 0; i < emPlNum; i++) {
        cPl *pl = emPlPtr[i];
        for (u32 j = 0; j < cPl::WEP_MAX; j++) {
            cPlWep *wep = pl->plWep[j];
            if (wep) {
                wep->Release();
                DELETE_WORK(wep, cMemory::HEAP_7, 1964);
            }
        }
        pl->releaseClothData();
        pl->Release();
        if (pl->getId() == EM_ID_PL_LAST) {
            DELETE_WORK(pl, cMemory::HEAP_DEFAULT, 1973);
        } else {
            DELETE_WORK(pl, cMemory::HEAP_7, 1976);
        }
    }
}

static inline void setLifeBarType(cEnemyHuman *em, u8 type)
{
    em->lifeBarType = type;
}

void cEmCtrl::Em_initialize()
{
    cEmGroupInfo::EM_GROUP_INFO *group;
    emDrawMax = g_emDrawMaxTbl[Game.roomNo];
    emDrawMaxAdd = 0;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_CRITICAL) == 1)
        criticalRate = 100;
    else
        criticalRate = 50;
    field_0x1069 = 0;
    criticalDmRate = 3.0f;
    moveFirstCreate();
    ComboRewardCtrl.itemFirstCreate();
    move_FirstCreate_PlTama();
    for (u32 i = 0; i < umaNum; i++) {
        cEm35 *em = (cEm35 *)CreateEm((eEmId)uma[i].id, 0);
        group = uma[i].group;
        for (int j = 0; j < 5; j++) {
            if (uma[i].emId == group->info[j].emId) {
                uma[i].em = em;
                group->info[j].hp = 5;
                group->info[j].em = em;
                group->info[j].initHp = 5;
                group->info[j].flag |= cEmGroupInfo::EM_INFO_NO_DEL;
                copyVec(em->pos, group->pos);
                em->emflg |= EMFLG_ON_MAT;
                em->Initialize();
                break;
            }
        }
    }
    emPlNum = 0;
    for (int i = 0; i < EM_PL_MAX; i++) {
        if (emPl[i].id == -1)
            continue;
        cPl *pl = (cPl *)CreateEm((eEmId)emPl[i].id, 0);
        int found = 0;
        pl->plKind = emPl[i].plKind;
        pl->wepKind = emPl[i].wepKind;
        pl->wepLevel = emPl[i].wepLevel;
        emPlPtr[emPlNum] = pl;
        emPlNum++;
        for (u32 j = 0; j < actGroupNum; j++) {
            group = actGroup[j];
            for (int k = 0; k < 5; k++) {
                if (pl->getId() == group->info[k].id && emPl[i].emId == group->info[k].emId) {
                    found = 1;
                    copyVec(pl->pos, group->pos);
                    if (group->unit->data.side == cEmGroupInfo::SIDE_FRIEND) {
                        setLifeBarType(pl, 6);
                        pl->emflg |= EMFLG_FRIEND;
                    } else {
                        setLifeBarType(pl, 3);
                        pl->emflg |= EMFLG_ENEMY;
                    }
                    PlCtrl.PlEm_commonInit(pl);
                    for (int no = 0; no < cPl::WEP_MAX; no++) {
                        if (pl->plWep[no])
                            pl->plWep[no]->Release();
                    }
                    pl->Release();
                    group->info[k].em = pl;
                    pl->emflg |= EMFLG_ON_MAT;
                    group->info[k].initHp = pl->getInitHp();
                    group->info[k].hp = pl->getInitHp();
                    group->info[k].flag |= cEmGroupInfo::EM_INFO_NO_DEL;
                    if (group->info[k].nameId == -1) {
                        group->info[k].initHp /= 2;
                        group->info[k].hp /= 2;
                    }
                    pl->group = group;
                    if (group->info[k].umaEmId != -1) {
                        for (u32 no = 0; no < umaNum; no++) {
                            if (uma[no].emId == group->info[k].umaEmId) {
                                uma[no].group->pos[0] = group->pos[0];
                                uma[no].group->pos[1] = group->pos[1];
                                uma[no].group->pos[2] = group->pos[2];
                                uma[no].group->pos[3] = 1.0f;
                                uma[no].group->angle = group->angle;
                                pl->uma = uma[no].em;
                                pl->umaQuickStart();
                                break;
                            }
                        }
                    }
                    break;
                }
            }
            if (found)
                break;
        }
    }
    setYarareNum = 0;
    for (s8 i = 0; i < SET_YARARE_MAX; i++)
        setYarare[i].on = 0;
    searchTurn = 0;
    field_0xd6c.clear();
    umaWorkNum = 0;
    comboItemNum = 0;
    basaraUpNum = 0;
    comboRank = 0;
    field_0xd8c = 0;
    field_0xd90 = 0;
    field_0xf98 = 0;
    field_0xf99 = 0;
    field_0xf9a = 0;
    field_0xf9b = 0;
    field_0xf9c = 0;
}

/* Puts the character emId on the horse umaId at once. */
void cEmCtrl::umaRide(u32 emId, u32 umaId)
{
    cPl *pl = (cPl *)pEmGroupInfo->getEmGroup_Unique_em_id(emId)->em;

    if (pl) {
        for (u32 i = 0; i < umaNum; i++) {
            if (uma[i].emId == umaId) {
                pl->uma = uma[i].em;
                pl->umaQuickStart();
                copyVec(pl->get_Group()->unit->pos, pl->getWorldPos());
                pEmGroupInfo->gameWaitDel(pl->get_Group(), 1);
                copyVec(pl->get_Group()->pos, pl->getWorldPos());
                int blockNo = EmCtrl.getBlockNo(pl->get_Group()->pos);
                pEmGroupInfo->setArray(pl->get_Group(), blockNo);
                pl->get_Group()->blockNo = blockNo + 1;
                pl->get_Group()->state = cEmGroupInfo::GROUP_WAIT;
                pEmGroupInfo->ckEmGroupInfo_act_wait(pl->get_Group(), pl->get_Group()->infoNum);
                break;
            }
        }
    }
}

/* And takes it off. */
void cEmCtrl::umaOri(u32 emId, u32 umaId)
{
    cPl *pl = (cPl *)pEmGroupInfo->getEmGroup_Unique_em_id(emId)->em;

    if (pl) {
        for (u32 i = 0; i < umaNum; i++) {
            if (uma[i].emId == umaId) {
                pl->umaQuickEnd();
                pl->uma = NULL;
                break;
            }
        }
    }
}

void cEmCtrl::Em_array_init()
{
    emMoveList.clear();
    moveList.clear();
    emArrayInit();
    actGroupNum = 0;
    emPlNum = 0;
    umaNum = 0;
    for (int i = 0; i < UMA_MAX; i++)
        uma[i].emId = -1;
    epTexDataNum = 0;
    for (int i = 0; i < EP_TEX_MAX; i++)
        epTexData[i] = NULL;
    epTexNoFreeNum = noload_epl_wep_tex_heap_obj_ofs[Game.roomNo];
    if (Game.get_pRoom()->scrNo < 0x20)
        camFadeDist = em_alpha_add_dist[Game.get_pRoom()->scrNo];
    else
        camFadeDist = 450.0f;
    battleNumMax = 3;
    attackInterval = 30;
    plWaitTime = 0;
    nameTekiNum = 0;
    nameEmDieNum = 0;
    tekiBossNum = 0;
    bossDieNum = 0;
    field_0xda4 = 0;
    field_0xda8 = 0;
    attackWait = 0;
    attackRate = 0;
    devilModeNum = 0;
    devilModeWait = 0;
}

static inline int isYarareFree(cYarare *work)
{
    /* FAKE: the bit is turned round before it is taken out; the plain test does it the other way round */
    if (((work->flag ^ cYarare::YARARE_USED) & cYarare::YARARE_USED) == 0)
        return 0;
    return 1;
}

cYarare *cEmCtrl::getYarareWork()
{
    cYarare *work = NULL;

    for (u32 i = 0; i < yarareWorkNum; i++) {
        if (isYarareFree(&yarareWork[i])) {
            work = &yarareWork[i];
            work->flag |= cYarare::YARARE_USED;
            break;
        }
    }
    return work;
}

void cEmCtrl::freeYarareWork(cYarare *work)
{
    work->flag &= ~cYarare::YARARE_USED;
}

OBA_SUB *cEmCtrl::getObaSub()
{
    OBA_SUB *work = NULL;

    for (u32 i = 0; i < obaSubWorkNum; i++) {
        if (obaSubWork[i].used == 0) {
            work = &obaSubWork[i];
            work->used = 1;
            break;
        }
    }
    return work;
}

void cEmCtrl::freeObaSubWork(OBA_SUB *work)
{
    work->used = 0;
}

/* Whose weapon it is. */
int cEmCtrl::getPlIdFromWepId(eEmId id)
{
    if (id < EM_ID_WEP_PL01)
        return 0;
    if (id < EM_ID_WEP_PL02)
        return 1;
    if (id < EM_ID_WEP_PL03)
        return 2;
    if (id < EM_ID_WEP_PL04)
        return 3;
    if (id < EM_ID_WEP_PL05)
        return 4;
    if (id < EM_ID_WEP_PL06)
        return 5;
    if (id < EM_ID_WEP_PL07)
        return 6;
    if (id < EM_ID_WEP_PL08)
        return 7;
    if (id < EM_ID_WEP_PL09)
        return 8;
    if (id < EM_ID_WEP_PL10)
        return 9;
    if (id < EM_ID_WEP_PL11)
        return 10;
    if (id < EM_ID_WEP_PL12)
        return 11;
    if (id < EM_ID_WEP_PL13)
        return 12;
    if (id < EM_ID_WEP_PL14)
        return 13;
    if (id < EM_ID_WEP_PL15)
        return 14;
    if (id < EM_ID_WEP_PL16)
        return 15;
    if (id < EM_ID_WEP_PL17)
        return 16;
    if (id < EM_ID_WEP_PL18)
        return 17;
    if (id < EM_ID_WEP_PL19)
        return 18;
    if (id < EM_ID_WEP_PL20)
        return 19;
    if (id < EM_ID_WEP000)
        return 20;
    return 0;
}

INCLUDE_ASM(CreateEm__7cEmCtrl5eEmIdUc);

/* -1 = one of the large soldiers. */
int cEmCtrl::getEmWorkType(eEmId id)
{
    switch (id) {
    CASE_ZAKO(24):
    CASE_ZAKO(25):
    CASE_ZAKO(26):
        return -1;
    }
    return 0;
}

/* Loads the files of a weapon that all soldiers of its kind share. */
cEmOrigin *cEmCtrl::CreateEm_ZakoWep(eEmId id, cEmOrigin *em)
{
    int kind;

    switch (id) {
    case EM_ID_WEP000:
    case EM_ID_WEP001:
    case EM_ID_WEP002:
    case EM_ID_WEP004:
    case EM_ID_WEP005:
    case EM_ID_WEP006:
    case EM_ID_WEP008:
    case EM_ID_WEP014:
    case EM_ID_WEP016:
    case EM_ID_WEP017:
    case EM_ID_WEP018:
    case EM_ID_WEP019:
    case EM_ID_WEP020:
    case EM_ID_WEP021:
    case EM_ID_WEP022:
    case EM_ID_WEP025:
    case EM_ID_WEP026:
    case EM_ID_WEP027:
    case EM_ID_WEP028:
    case EM_ID_WEP029:
    case EM_ID_WEP030:
    case EM_ID_WEP036:
    case EM_ID_WEP037:
    case EM_ID_WEP038:
    case EM_ID_WEP039:
    case EM_ID_WEP040:
    case EM_ID_WEP041:
    case EM_ID_WEP047:
    case EM_ID_WEP048:
    case EM_ID_WEP049:
    case EM_ID_WEP050:
    case EM_ID_WEP051:
    case EM_ID_WEP056:
    case EM_ID_WEP057:
    case EM_ID_WEP058:
    case EM_ID_WEP059:
    case EM_ID_WEP060:
    case EM_ID_WEP061:
    case EM_ID_WEP062:
    case EM_ID_WEP063:
    case EM_ID_WEP064:
    case EM_ID_WEP065:
        kind = 2;
        break;
    default:
        kind = 0;
        break;
    }
    switch (id) {
    case EM_ID_WEP000:
        em->mdbNo = 0xA9B;
        em->t32No = 0xE93;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP001:
        em->mdbNo = 0xA9C;
        em->t32No = 0xE93;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP002:
        em->mdbNo = 0xA9D;
        em->t32No = 0xE93;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP003:
        em->mdbNo = 0xAA3;
        em->t32No = 0xE9B;
        em->pkmNo = 0x9EA;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP004:
        em->mdbNo = 0xA9E;
        em->t32No = 0xE93;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP005:
        em->mdbNo = 0xA9F;
        em->t32No = 0xE97;
        em->pkmNo = 0xA0B;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP006:
        em->mdbNo = 0xB6B;
        em->t32No = 0xE97;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP007:
        em->mdbNo = 0xB6D;
        em->t32No = 0xF60;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP008:
        em->mdbNo = 0xA5D;
        em->t32No = 0xE58;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP009:
        em->mdbNo = 0xA5E;
        em->t32No = 0xE57;
        em->pkmNo = 0xA03;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP010:
        em->mdbNo = 0xB6E;
        em->t32No = 0xF61;
        em->pkmNo = 0x9ED;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP011:
        em->mdbNo = 0xB6C;
        em->t32No = 0xF5F;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP012:
        em->mdbNo = 0xA5F;
        em->t32No = 0xE58;
        em->pkmNo = 0xA04;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP013:
        em->mdbNo = 0xA60;
        em->t32No = 0xE59;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP014:
        em->mdbNo = 0xA61;
        em->t32No = 0xE58;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP015:
        em->mdbNo = 0xA62;
        em->t32No = 0xE57;
        em->pkmNo = 0xA05;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP016:
        em->mdbNo = 0xA63;
        em->t32No = 0xE5B;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP017:
        em->mdbNo = 0xA64;
        em->t32No = 0xE5C;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP018:
        em->mdbNo = 0xA65;
        em->t32No = 0xE5D;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP019:
        em->mdbNo = 0xA66;
        em->t32No = 0xE5E;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP020:
        em->mdbNo = 0xA67;
        em->t32No = 0xE5F;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP021:
        em->mdbNo = 0xA68;
        em->t32No = 0xE60;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP022:
        em->mdbNo = 0xA69;
        em->t32No = 0xE61;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP023:
        em->mdbNo = 0xA6A;
        em->t32No = 0xE62;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP024:
        em->mdbNo = 0xA6B;
        em->t32No = 0xE63;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP025:
        em->mdbNo = 0xA6C;
        em->t32No = 0xE64;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP026:
        em->mdbNo = 0xA6D;
        em->t32No = 0xE65;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP027:
        em->mdbNo = 0xA6E;
        em->t32No = 0xE66;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP028:
        em->mdbNo = 0xA6F;
        em->t32No = 0xE67;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP029:
        em->mdbNo = 0xA70;
        em->t32No = 0xE68;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP030:
        em->mdbNo = 0xA71;
        em->t32No = 0xE69;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP031:
        em->mdbNo = 0xA72;
        em->t32No = 0xE6A;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP032:
        em->mdbNo = 0xA73;
        em->t32No = 0xE6B;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP033:
        em->mdbNo = 0xA74;
        em->t32No = 0xE6C;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP034:
        em->mdbNo = 0xA75;
        em->t32No = 0xE6D;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP035:
        em->mdbNo = 0xA76;
        em->t32No = 0xE6E;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP036:
        em->mdbNo = 0xA77;
        em->t32No = 0xE6F;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP037:
        em->mdbNo = 0xA78;
        em->t32No = 0xE70;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP038:
        em->mdbNo = 0xA79;
        em->t32No = 0xE71;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP039:
        em->mdbNo = 0xA7A;
        em->t32No = 0xE72;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP040:
        em->mdbNo = 0xA7B;
        em->t32No = 0xE70;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP041:
        em->mdbNo = 0xA7C;
        em->t32No = 0xE74;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP042:
        em->mdbNo = 0xA7D;
        em->t32No = 0xE75;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP043:
        em->mdbNo = 0xA7E;
        em->t32No = 0xE75;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP044:
        em->mdbNo = 0xA7F;
        em->t32No = 0xE77;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP045:
        em->mdbNo = 0xA80;
        em->t32No = 0xE78;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP046:
        em->mdbNo = 0xA81;
        em->t32No = 0xE79;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP047:
        em->mdbNo = 0xA82;
        em->t32No = 0xE7A;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP048:
        em->mdbNo = 0xA83;
        em->t32No = 0xE7B;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP049:
        em->mdbNo = 0xA84;
        em->t32No = 0xE7C;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP050:
        em->mdbNo = 0xA85;
        em->t32No = 0xE7D;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP051:
        em->mdbNo = 0xA86;
        em->t32No = 0xE7E;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP052:
        em->mdbNo = 0xA87;
        em->t32No = 0xE7F;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP053:
        em->mdbNo = 0xA88;
        em->t32No = 0xE80;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP054:
        em->mdbNo = 0xA89;
        em->t32No = 0xE81;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP055:
        em->mdbNo = 0xA8A;
        em->t32No = 0xE82;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP056:
        em->mdbNo = 0xA8B;
        em->t32No = 0xE83;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP057:
        em->mdbNo = 0xA8C;
        em->t32No = 0xE84;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP058:
        em->mdbNo = 0xA8D;
        em->t32No = 0xE85;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP059:
        em->mdbNo = 0xA8E;
        em->t32No = 0xE86;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP060:
        em->mdbNo = 0xA8F;
        em->t32No = 0xE87;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP061:
        em->mdbNo = 0xA90;
        em->t32No = 0xE88;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP062:
        em->mdbNo = 0xA91;
        em->t32No = 0xE89;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP063:
        em->mdbNo = 0xA92;
        em->t32No = 0xE8A;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP064:
        em->mdbNo = 0xA93;
        em->t32No = 0xE8B;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP065:
        em->mdbNo = 0xA94;
        em->t32No = 0xE8C;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    }
    em->setId(id);
    em->state = cObj::OBJ_ACTIVE | cObj::OBJ_SIGNAL | cObj::OBJ_SHOW;
    EmDataSetup_ZAKO(em, kind);
    return em;
}

/* Makes em, which was in use before, another soldier or weapon. */
void cEmCtrl::CopyEm_Zako(eEmId id, cEnemy *em)
{
    cEmOrigin *origin = NULL;
    int isWep = 0;

    em->emflg = 0;
    em->emflgOld = 0;
    switch (id) {
    CASE_ZAKO(0):
        em->emType = 0;
        break;
    CASE_ZAKO(1):
        em->emType = 1;
        break;
    CASE_ZAKO(2):
        em->emType = 2;
        break;
    CASE_ZAKO(3):
        em->emType = 3;
        break;
    CASE_ZAKO(4):
        em->emType = 4;
        break;
    CASE_ZAKO(5):
        em->emType = 5;
        break;
    CASE_ZAKO(6):
        em->emType = 6;
        break;
    CASE_ZAKO(7):
        em->emType = 7;
        break;
    CASE_ZAKO(8):
        em->emType = 8;
        break;
    CASE_ZAKO(9):
        em->emType = 9;
        break;
    CASE_ZAKO(10):
        em->emType = 10;
        break;
    CASE_ZAKO(11):
        em->emType = 11;
        break;
    CASE_ZAKO(12):
        em->emType = 12;
        break;
    CASE_ZAKO(13):
        em->emType = 13;
        break;
    CASE_ZAKO(14):
        em->emType = 14;
        break;
    CASE_ZAKO(15):
        em->emType = 15;
        break;
    CASE_ZAKO(16):
        em->emType = 16;
        break;
    CASE_ZAKO(17):
        em->emType = 17;
        break;
    CASE_ZAKO(18):
        em->emType = 18;
        break;
    CASE_ZAKO(19):
        em->emType = 19;
        break;
    CASE_ZAKO(20):
        em->emType = 20;
        break;
    CASE_ZAKO(21):
        em->emType = 21;
        break;
    CASE_ZAKO(22):
        em->emType = 22;
        break;
    CASE_ZAKO(23):
        em->emType = 23;
        break;
    CASE_ZAKO(24):
        em->emType = 24;
        break;
    CASE_ZAKO(25):
        em->emType = 25;
        break;
    CASE_ZAKO(26):
        em->emType = 26;
        break;
    CASE_ZAKO(27):
        em->emType = 22;
        break;
    CASE_ZAKO(28):
        em->emType = 17;
        break;
    case EM_ID_WEP000:
    case EM_ID_WEP001:
    case EM_ID_WEP004:
    case EM_ID_WEP008:
    case EM_ID_WEP014:
    case EM_ID_WEP016:
    case EM_ID_WEP017:
    case EM_ID_WEP018:
    case EM_ID_WEP020:
    case EM_ID_WEP021:
    case EM_ID_WEP022:
    case EM_ID_WEP025:
    case EM_ID_WEP026:
    case EM_ID_WEP028:
    case EM_ID_WEP029:
    case EM_ID_WEP030:
    case EM_ID_WEP036:
    case EM_ID_WEP037:
    case EM_ID_WEP039:
    case EM_ID_WEP040:
    case EM_ID_WEP041:
    case EM_ID_WEP047:
    case EM_ID_WEP048:
    case EM_ID_WEP050:
    case EM_ID_WEP051:
    case EM_ID_WEP056:
    case EM_ID_WEP057:
    case EM_ID_WEP058:
    case EM_ID_WEP059:
    case EM_ID_WEP060:
    case EM_ID_WEP061:
    case EM_ID_WEP062:
    case EM_ID_WEP063:
    case EM_ID_WEP064:
    case EM_ID_WEP065:
        isWep = 1;
        break;
    }
    em->setId(id);
    em->state = cObj::OBJ_ACTIVE | cObj::OBJ_SIGNAL | cObj::OBJ_SHOW;
    if (isWep) {
        for (u32 i = 0; i < wepOriginNum; i++) {
            if (wepOrigin[i].getId() == em->getId()) {
                origin = &wepOrigin[i];
                em->mdbNo = origin->mdbNo;
                em->t32No = origin->t32No;
                em->pkmNo = origin->pkmNo;
                em->pksNo = origin->pksNo;
                break;
            }
        }
    } else {
        for (u32 i = 0; i < zakoOriginNum; i++) {
            if (zakoOrigin[i].getId() == em->getId()) {
                origin = &zakoOrigin[i];
                em->mdbNo = origin->mdbNo;
                em->t32No = origin->t32No;
                em->pkmNo = origin->pkmNo;
                em->pksNo = origin->pksNo;
                break;
            }
        }
    }
    em->alphaType = 0;
    em->clutNo = 0;
    em->useMaterialNo = 0;
    em->clutChange = 0;
    em->setDmCnt(0);
    em->dm.isHit = 0;
    em->setupModel_MdbTCopy(origin, isWep);
    if (em->pkmNo != FILE_NONE)
        em->motionPtr = ObjLoad.getPkmPtr(em->pkmNo);
    if (em->pksNo != FILE_NONE)
        em->sequencePtr = ObjLoad.getPksPtr(em->pksNo);
}

/* Is there a model that this one can be copied from? */
int cEmCtrl::ckCopyMotoWork(eEmId id)
{
    u32 i;

    for (i = 0; i < wepOriginNum; i++) {
        if (wepOrigin[i].getId() == id)
            return 1;
    }
    for (i = 0; i < zakoOriginNum; i++) {
        if (zakoOrigin[i].getId() == id)
            return 1;
    }
    return 0;
}

/* The sword of the generals of an army. */
int cEmCtrl::getArmyWeapon(eArmyId army)
{
    switch (army) {
    case 0:
    case 8:
    case 9:
        return EM_ID_WEP056;
    case 1:
    case 5:
    case 10:
        return EM_ID_WEP058;
    case 2:
    case 4:
    case 6:
    case 12:
        return EM_ID_WEP060;
    case 3:
    case 11:
    case 13:
        return EM_ID_WEP062;
    case 7:
        return EM_ID_WEP064;
    }
    return EM_ID_NONE;
}

/* -1 = no room for a model of num parts. */
int cEmCtrl::ckPartsWorkNum(u32 num)
{
    if (Memory.getHeapRest(cMemory::HEAP_PARTS) / PARTS_WORK_SIZE <= num + 54)
        return -1;
    return 0;
}

cEnemy *cEmCtrl::CreateEmWepE(eEmId id)
{
    if (Memory.getHeapRest(cMemory::HEAP_ENEMY_WEAPON)) {
        pEmGroupInfo->emWepNum++;
        return dynamic_cast<cEnemy *>(EmCtrl.CreateEm(id, 0));
    }
    return NULL;
}

void cEmCtrl::EmWepWorkDel(cEnemy *em)
{
    if (em) {
        DELETE_WORK(em, cMemory::HEAP_ENEMY_WEAPON, 6638);
        pEmGroupInfo->emWepNum--;
    }
}

/* Makes room for one more weapon. */
void cEmCtrl::EmWepWorkFree()
{
    if (pEmGroupInfo->emWepNum >= EM_WEP_MAX) {
        cEmWep *wep = pEmGroupInfo->stockWep.getLast();
        if (wep) {
            pEmGroupInfo->stockWep.del(wep);
            EmWepWorkDel(wep);
        }
    }
}

/* Gives em a weapon that is no longer in use, or a new one. */
static inline void setStockWep(cEmCtrl *emCtrl, cEmBase *em, eEmId id)
{
    cEmWep *wep = pEmGroupInfo->stockWep.getLast();

    if (wep == NULL) {
        emCtrl->EmWepWorkFree();
        em->setWep00Ptr((cEmWep *)EmCtrl.CreateEmWepE(id));
    } else {
        pEmGroupInfo->stockWep.del(wep);
        emCtrl->CopyEm_Zako(id, wep);
        em->setWep00Ptr(wep);
    }
    if (em->getWep00Ptr())
        em->getWep00Ptr()->Initialize();
}

static inline void setNewWep00(cEmCtrl *emCtrl, cEmBase *em, eEmId id)
{
    emCtrl->EmWepWorkFree();
    em->setWep00Ptr((cEmWep *)EmCtrl.CreateEmWepE(id));
    if (em->getWep00Ptr())
        em->getWep00Ptr()->Initialize();
}

static inline void setNewWep01(cEmCtrl *emCtrl, cEmBase *em, eEmId id)
{
    emCtrl->EmWepWorkFree();
    em->setWep01Ptr((cEmWep *)EmCtrl.CreateEmWepE(id));
    if (em->getWep01Ptr())
        em->getWep01Ptr()->Initialize();
}

/* Gives a new enemy what it carries. */
void cEmCtrl::EnemyInit(cEmBase *em, u32)
{
    int army = 1;

    if (em->emflg & EMFLG_FRIEND)
        army = Game.get_pRoom()->armyMikata;
    else if (em->emflg & EMFLG_ENEMY)
        army = Game.get_pRoom()->armyTeki;
    switch (em->getEmType()) {
    case 0:
        setStockWep(this, em, (eEmId)get_WepeID(EM_ID_WEP000, (eArmyId)army));
        break;
    case 1:
        setStockWep(this, em, (eEmId)get_WepeID(EM_ID_WEP001, (eArmyId)army));
        break;
    case 2:
    case 3:
        setNewWep00(this, em, (eEmId)get_WepeID(EM_ID_WEP002, (eArmyId)army));
        break;
    case 4:
        setNewWep00(this, em, EM_ID_WEP005);
        break;
    case 5:
        setStockWep(this, em, EM_ID_WEP016);
        break;
    case 6:
    case 7:
        setStockWep(this, em, (eEmId)get_WepeID(EM_ID_WEP004, (eArmyId)army));
        setNewWep01(this, em, (eEmId)get_WepeID(EM_ID_WEP013, (eArmyId)army));
        break;
    case 8:
    case 10:
    case 12:
    case 14:
        setStockWep(this, em, (eEmId)get_WepeID(EM_ID_WEP056, (eArmyId)army));
        if (army == 9 && em->getEmType() == 14)
            setNewWep01(this, em, (eEmId)get_WepeID(EM_ID_WEP013, (eArmyId)army));
        break;
    case 9:
    case 11:
    case 13:
    case 15:
        setStockWep(this, em, (eEmId)get_WepeID(EM_ID_WEP057, (eArmyId)army));
        if (army == 9 && em->getEmType() == 15)
            setNewWep01(this, em, (eEmId)get_WepeID(EM_ID_WEP013, (eArmyId)army));
        break;
    case 16:
        setNewWep00(this, em, (eEmId)get_WepeID(EM_ID_WEP001, (eArmyId)army));
        setNewWep01(this, em, (eEmId)get_WepeID(EM_ID_WEP011, (eArmyId)army));
        break;
    case 17:
        setNewWep00(this, em, (eEmId)get_WepeID(EM_ID_WEP006, (eArmyId)army));
        if (army == 13)
            setNewWep01(this, em, (eEmId)get_WepeID(EM_ID_WEP013, (eArmyId)army));
        break;
    case 18:
        setNewWep00(this, em, EM_ID_WEP003);
        break;
    case 19:
        setNewWep00(this, em, (eEmId)get_WepeID(EM_ID_WEP015, (eArmyId)army));
        break;
    case 20:
        setNewWep00(this, em, (eEmId)get_WepeID(EM_ID_WEP009, (eArmyId)army));
        break;
    case 21:
        setNewWep00(this, em, EM_ID_WEP012);
        break;
    case 22:
        setNewWep00(this, em, EM_ID_WEP010);
        break;
    case 23:
        setNewWep00(this, em, EM_ID_WEP007);
        break;
    case 26:
        setStockWep(this, em, EM_ID_WEP001);
        break;
    case 42:
        break;
    }
    int blockNo = (int)(em->pos[2] / 200.0f) * cEmGroupInfo::BLOCK_NUM + (int)(em->pos[0] / 200.0f);
    em->blockNoOld = blockNo;
    em->blockNo = blockNo;
    emSE_Init(em);
}

void cEmCtrl::emSE_Init(cEmBase *em)
{
    if (em->emflg & EMFLG_FRIEND) {
        em->voiceNo = 140;
    } else if (em->nameId != -1) {
        em->voiceNo = 220;
    } else {
        switch (em->emType) {
        case 42:
            scePrintf("VOICE NO ENEMY!!");
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 22:
        case 23:
            switch ((u8)(GameRnd() % 3)) {
            case 0:
                em->voiceNo = 60;
                break;
            case 1:
                em->voiceNo = 80;
                break;
            case 2:
                em->voiceNo = 100;
                break;
            }
            break;
        case 6:
        case 7:
            em->voiceNo = 120;
            break;
        case 18:
        case 19:
            em->voiceNo = 160;
            break;
        case 20:
        case 21:
            em->voiceNo = 180;
            break;
        }
    }
    u16 ofs[27] = { 0 };
    em->voiceOfs = ofs[em->emType];
}

void cEmCtrl::emArrayInit()
{
    EmCtrl.emArrayClear();
    EmCtrl.efmArrayClear();
}

void cEmCtrl::emDrawClipCk(cEnemyHuman *em)
{
    int z = (int)(em->pos[2] / 200.0f);
    int x = (int)(em->pos[0] / 200.0f);
    em->setBlockNo(z * cEmGroupInfo::BLOCK_NUM + x);
    z = (int)(em->pos[2] / 20.0f);
    x = (int)(em->pos[0] / 20.0f);
    int row = z * 10;
    em->setEmBlockNo(row * cEmGroupInfo::BLOCK_NUM + x);
}

/* The horse next to the player that he can get on. */
cEnemyHuman *cEmCtrl::ckPlUma(cPl *pl, u32 *ok)
{
    if (ok)
        *ok = 1;
    if (pl->plFlag & PLFLG_NO_UMA) {
        if (ok)
            *ok = 0;
    }
    for (cEnemyHuman *em = EmCtrl.emArrayMoveBegin(); em; em = em->next) {
        if ((em->emflg & EMFLG_UMA) && ((cEm35 *)em)->ckUmaOri() && !em->isEmDie()) {
            if (capVu0LengthAB(em->getWorldPos(), pl->getWorldPos()) < 25.0f && Dest_ck(pl->pos, pl->ang[1], em->pos, PI)) {
                VEC from;
                VEC to;
                u32 hit;

                copyVec(from, pl->getWorldPos());
                copyVec(to, em->getWorldPos());
                from[1] += 5.0f;
                to[1] += 5.0f;
                cAD.HitCheck(hit, from, to, 0x1000, 0, 0, NULL, NULL);
                if (hit == 0)
                    return em;
            }
        }
    }
    return NULL;
}

INCLUDE_ASM(emCamSort__7cEmCtrl);

/* One far away that the camera does not see is not drawn. */
void cEmCtrl::emClipOutCk(cEnemyHuman *em)
{
    em->state |= cObj::OBJ_ACTIVE;
    if (em->emflg & EMFLG_KAGE) {
        if (em->emType != 36)
            ((cEmBase *)em)->em_kage_del();
    }
    if (!CamWork.CheckViewVolumeXZEm(em->pos, 1.0f, 0)) {
        if (em->camDist > 200.0f)
            em->state &= ~cObj::OBJ_ACTIVE;
    }
    em->hide = 1;
}

/* A character that the player can be too takes the place of four soldiers. */
void cEmCtrl::EmDrawMaxCtrl()
{
    int num = EmCtrl.friendEmPlNum * 4;

    if (Game.roomNo == 13) {
        num += EmCtrl.tekiEmPlNum * 4;
        EmCtrl.emDrawMaxAdd = -num;
    } else if (Game.roomNo == 0) {
        num += EmCtrl.tekiEmPlNum * 4;
        if (num >= 15)
            EmCtrl.emDrawMaxAdd = -5;
        else if (emDrawMax - num < 10)
            EmCtrl.emDrawMaxAdd = -5;
        else
            EmCtrl.emDrawMaxAdd = -num;
    } else if (Game.roomNo == 4) {
        num += EmCtrl.tekiEmPlNum * 3;
        EmCtrl.emDrawMaxAdd = -num;
    } else if (emDrawMax - num < 10) {
        if (emDrawMax >= 10)
            EmCtrl.emDrawMaxAdd = 10 - emDrawMax;
    } else {
        EmCtrl.emDrawMaxAdd = -num;
    }
}

void cEmCtrl::EmMove()
{
    EmMdlMove();
    pEmGroupInfo->memCk();
    TobiCtrl.tbMove();
    pEmGroupInfo->move_act();
    pEmGroupInfo->memCk();
    EmDrawMaxCtrl();
    TobiCtrl.Tobi_SetEmArray();
}

INCLUDE_ASM(EmMoveCore__7cEmCtrlP11cEnemyHuman);

INCLUDE_ASM(EmMovePreparation__7cEmCtrl);

INCLUDE_ASM(isDrawPositionNowAndOld__7cEmCtrlP11cEnemyHuman);

INCLUDE_ASM(EmMdlMove__7cEmCtrl);

INCLUDE_ASM(EmSearchNear__7cEmCtrlR11cEnemyHumanUiRf);

INCLUDE_ASM(EmDist__7cEmCtrlR6cEnemyT1);

INCLUDE_ASM(getNowEmNum__7cEmCtrl);

INCLUDE_ASM(getEmId__7cEmCtrlUiUi);

INCLUDE_ASM(retLife__7cEmCtrlUi);

INCLUDE_ASM(EmArmyOnlyEmWepLoad__7cEmCtrl7eArmyId);

INCLUDE_ASM(EmDefaultEmWepLoad__7cEmCtrl);

INCLUDE_ASM(EmDataLoad__7cEmCtrlUi);

INCLUDE_ASM(EmDataSetup__7cEmCtrlP6cEnemy);

INCLUDE_ASM(EmDataSetup_ZAKO__7cEmCtrlP9cEmOrigini);

INCLUDE_ASM(SearchTobiTarget__7cEmCtrlR6cEnemyR23SEARCH_TOBI_TARGET_DATARUsUc);

INCLUDE_ASM(getBlockNo__7cEmCtrlPf);

INCLUDE_ASM(em_clip_ck__7cEmCtrlP11cEnemyHuman);

INCLUDE_ASM(call_Attack_SE__7cEmCtrlPf5eEmId);

INCLUDE_ASM(call_DmCheck_SE__7cEmCtrlPfUiUiUc);

INCLUDE_ASM(call_Guard_SE__7cEmCtrlPfUiUi);

INCLUDE_ASM(countdown_SE_Count__7cEmCtrl);

INCLUDE_ASM(setWepIdData__7cEmCtrlPUsUiUcUcUc);

INCLUDE_ASM(setBuffWepId__7cEmCtrlPUsiUs);

INCLUDE_ASM(checkSameWepId__7cEmCtrlPUsiUs);

INCLUDE_ASM(setEmMoveBlock__7cEmCtrl);

INCLUDE_ASM(move_FirstCreate_PlTama__7cEmCtrl);

INCLUDE_ASM(set_FirstCreate_PlTama__7cEmCtrl5eEmId);

INCLUDE_ASM(initFirstCreate_PlTama__7cEmCtrl);

INCLUDE_ASM(endFirstCreate_PlTama__7cEmCtrl);

INCLUDE_ASM(initFirstCreate__7cEmCtrl);

INCLUDE_ASM(endFirstCreate__7cEmCtrl);

INCLUDE_ASM(setFirstCreate__7cEmCtrl5eEmId);

INCLUDE_ASM(moveFirstCreate__7cEmCtrl);

INCLUDE_ASM(ck_WepeUse__7cEmCtrl5eEmId7eArmyIdT2);

INCLUDE_ASM(getFeverDamageRate__7cEmCtrl);

INCLUDE_ASM(emArrayPushBack__7cEmCtrlP4cObj);

INCLUDE_ASM(emArrayBegin__7cEmCtrl);

INCLUDE_ASM(emArrayEnd__7cEmCtrl);

INCLUDE_ASM(emArraySize__7cEmCtrl);

INCLUDE_ASM(emArrayClear__7cEmCtrl);

void cEmCtrl::emArrayMovePushBack(cEnemyHuman *em)
{
    emMoveList.add(em);
}

INCLUDE_ASM(emArrayMoveBegin__7cEmCtrl);

INCLUDE_ASM(emArrayMoveEnd__7cEmCtrl);

INCLUDE_ASM(emArrayMoveSize__7cEmCtrl);

INCLUDE_ASM(emArrayMoveClear__7cEmCtrl);

void cEmCtrl::emArrayMoveErase(cEnemyHuman *em)
{
    emMoveList.del(em);
}

INCLUDE_ASM(efmArrayPushBack__7cEmCtrlP4cObj);

INCLUDE_ASM(efmArrayBegin__7cEmCtrl);

INCLUDE_ASM(efmArrayEnd__7cEmCtrl);

INCLUDE_ASM(efmArraySize__7cEmCtrl);

INCLUDE_ASM(efmArrayClear__7cEmCtrl);

INCLUDE_ASM(getExpRate__7cEmCtrl);

INCLUDE_ASM(get_WepeID__7cEmCtrl5eEmId7eArmyId);

INCLUDE_ASM(setExpItem__7cEmCtrlP11cEnemyHumani);

INCLUDE_ASM(ck_DemonArmy__7cEmCtrls);

INCLUDE_ASM(ckR010EmComData__7cEmCtrl);

INCLUDE_ASM(setBukaAtk__7cEmCtrlUs);

INCLUDE_ASM(addDevilModeNum__7cEmCtrl);

INCLUDE_ASM(subDevilModeNum__7cEmCtrl);

INCLUDE_ASM(__static_initialization_and_destruction_0$cEmCtrl);

INCLUDE_ASM(_GLOBAL_$I$D__muhon_prog_cEmCtrl.cpp53aaaa);

INCLUDE_ASM(_GLOBAL_$D$D__muhon_prog_cEmCtrl.cpp0Xbaaa);
