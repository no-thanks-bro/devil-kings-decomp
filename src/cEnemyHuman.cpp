/* Everything that moves on the ground (class cEnemyHuman): how it finds a target and the route to it, the effects of fire, ice,
   thunder and darkness, and being held by something (horse, snowball, a grip that drains health). */
#include "cEnemyHuman.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEm35.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "global.h"
#include "libc.h"
#include "main.h"
#include "stageGrid.h"
#include "sub.h"

enum
{
    ATTR_DAMAGE = 300, /* the health that thunder and ice cost; only the player can kill with them */
    DARK_HIT_HP = 250, /* the health that a hit with darkness gives back to the attacker */
    DARK_HIT_HP_WEAK = 10
};

/* The effects */
enum
{
    EFF_ICE = 0x16,
    EFF_CRITICAL = 0x66,
    EFF_FIRE = 0x70,
    EFF_LAST_HIT = 0x86,
    EFF_FIRE_START = 0x87,
    EFF_THUNDER = 0xD9,
    EFF_ATTR_4 = 0x179,
    EFF_DARK = 0x198,
    EFF_ICE_BREAK = 0x19A,
    EFF_HIT_NO_MARK = 0x1FF,
    EFF_LAST_HIT_PL = 0x32B
};

/* The sounds of cEmCtrl::call_DmCheck_SE */
enum
{
    DM_SE_THUNDER = 0x36,
    DM_SE_FIRE = 0x37,
    DM_SE_ICE_BREAK = 0x38,
    DM_SE_DARK = 0x39,
    DM_SE_ICE = 0x3B
};

/* The cell of the grid that p is in, in the numbering of the route data. */
static inline int getRootBlockNo(cRoot &root, f32 *p)
{
    return (int)(p[0] / root.blockSize) + (int)(p[2] / root.blockSize) * root.blockNumX;
}

int cEnemyHuman::getRoot(f32 *out, f32 *from, f32 *to, u8 blockNo)
{
    RootPoint startPoint;
    RootPoint endPoint;
    u8 startNo;
    u8 endNo;

    if (EmCtrl.rootFile == NULL) {
        copyVec(out, to);
        return 0;
    }
    if (!EmCtrl.root.setRootPack(EmCtrl.rootFile, blockNo)) {
        copyVec(out, to);
        return 0;
    }
    u8 endBlockNo = getRootBlockNo(EmCtrl.root, to);
    EmCtrl.root.getPointFromNearPos(&startPoint, from, &startNo);
    EmCtrl.root.setStartRoot(startNo);
    if (blockNo != endBlockNo) {
        EmCtrl.root.setEndRoot2(EmCtrl.root.getBlockDirection(blockNo, endBlockNo));
    } else {
        EmCtrl.root.getPointFromNearPos(&endPoint, to, &endNo);
        EmCtrl.root.setEndRoot(endNo);
    }
    int stepNum = EmCtrl.root.getRootStepNum();
    if (stepNum == 0) {
        copyVec(out, from);
        return -1;
    }
    VEC now;
    VEC next;
    copyVec(now, from);
    now[1] = 0.0f;
    EmCtrl.root.getRootPos(0, next);
    if (capVu0LengthAB(now, next) < 80.0f) {
        if (stepNum == 1) {
            copyVec(out, next);
            return 1;
        }
        EmCtrl.root.getRootPos(1, out);
    } else {
        copyVec(out, next);
    }
    return 0;
}

int cEnemyHuman::SetTarget_Captain(f32 *out, f32 *from, f32 *to)
{
    VEC start;
    VEC end;

    copyVec(start, from);
    copyVec(end, to);
    start[1] += 5.0f;
    end[1] += 5.0f;
    if (!cAD.HitCheck(start, end, ATARI_WALL, 0)) {
        copyVec(out, to);
        emBaseFlg &= ~EMBASEFLG_ROOT;
        return 0;
    }
    u32 flag = EMBASEFLG_ROOT;
    if ((emBaseFlg & flag) && !(get_Vu0LengthAB(from, out) < 80.0f))
        return 0;
    if (!(emBaseFlg & flag)) {
        rootBlockNo = getRootBlockNo(EmCtrl.root, from);
        emBaseFlg |= flag;
    }
    int result = getRoot(out, from, to, rootBlockNo);
    if (result == 1) {
        u8 endBlockNo = getRootBlockNo(EmCtrl.root, to);
        if (rootBlockNo != endBlockNo) {
            u8 dir = EmCtrl.root.getBlockDirection(rootBlockNo, endBlockNo);
            EmCtrl.root.getRootBlock(rootBlockNo, rootBlockNo, dir);
        } else {
            copyVec(out, getWorldPos());
            emBaseFlg &= ~EMBASEFLG_ROOT;
            return 1;
        }
    } else if (result == -1) {
        copyVec(out, from);
        emBaseFlg &= ~EMBASEFLG_ROOT;
        return 1;
    }
    return 0;
}

int cEnemyHuman::SetTarget_Member(f32 *out, f32 *to)
{
    VEC place;
    MTX rot;
    cEnemyHuman *leader = groupManager;

    if (wallTurnWait == 0) {
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, leader->ang[1]);
        sceVu0ApplyMatrix(place, rot[0], groupOfs);
        capVu0AddVectorXYZ(place, leader->movePos, place);
        if (get_Vu0LengthAB(pos, to) < 100.0f)
            copyVec(out, to);
        else
            copyVec(out, place);
    } else if (get_Vu0LengthAB(getWorldPos(), leader->getWorldPos()) < 100.0f) {
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, leader->ang[1]);
        sceVu0ApplyMatrix(place, rot[0], groupOfs);
        capVu0AddVectorXYZ(place, leader->movePos, place);
        copyVec(out, place);
    } else if (SetTarget_Captain(out, getWorldPos(), leader->getWorldPos()) == 1) {
        return 1;
    }
    return 0;
}

int cEnemyHuman::SearchRoot(f32 *to)
{
    if (groupManager == NULL) {
        if (SetTarget_Captain(movePos, getWorldPos(), to) == 1)
            return 1;
    } else {
        if (SetTarget_Member(movePos, to) == 1)
            return 1;
    }
    return 0;
}

void cEnemyHuman::plus_randam_pos(f32 *p)
{
    p[0] += GameRand_set_sp1_1() * 100.0f;
    p[2] += GameRand_set_sp1_1() * 100.0f;
}

void cEnemyHuman::Search_EventRoot()
{
    cEnemyHuman *leader = groupManager;

    if (leader == NULL) {
        cEmGroupInfo::EM_GROUP_INFO *info = group;
        copyVec(movePos, info->rootPos);
        copyVec(basePos, movePos);
        copyVec(info->pos, getWorldPos());
        baseBlockNo = EmCtrl.getBlockNo(basePos);
    } else {
        VEC place;
        MTX rot;

        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, leader->ang[1]);
        sceVu0ApplyMatrix(place, rot[0], groupOfs);
        capVu0AddVectorXYZ(movePos, leader->getWorldPos(), place);
        copyVec(basePos, movePos);
        baseBlockNo = EmCtrl.getBlockNo(basePos);
    }
}

/* Every eighth frame: chooses a target among the opponents and decides where to go: to the target, along the route of the
   unit or back to its position. In the frames between, target is NULL. */
void cEnemyHuman::Search_Target()
{
    if (EmCtrl.searchTurn == (uniqueId & 7)) {
        VEC to;
        int go;

        emBaseFlg &= ~EMBASEFLG_TARGET_PL;
        if (emflg & EMFLG_FRIEND)
            target = EmCtrl.EmSearchNear(*this, EMFLG_ENEMY, targetDist);
        else
            target = EmCtrl.EmSearchNear(*this, EMFLG_FRIEND, targetDist);
        emBaseFlg &= ~EMBASEFLG_STAY;
        emBaseFlg &= ~EMBASEFLG_EVENT_ROOT;
        if (target) {
            if (PlCtrl.pPl == target)
                emBaseFlg |= EMBASEFLG_TARGET_PL;
            copyVec(to, target->getOldWorldPos());
            if (group->rootState == cEmGroupInfo::UNIT_WALK) {
                if (group->unit->rootKind & cEmGroupInfo::ROOT_KEEP_WAY)
                    go = GO_EVENT_ROOT;
                else
                    go = EmCtrl.getBlockNo(to) != blockNo;
            } else {
                go = GO_BASE;
                if (emSearchBlockCk(to, moveArea))
                    go = GO_TARGET;
            }
            targetOn = 1;
            if ((emBaseFlg2 & EMBASEFLG2_ATK_DASH) && go == GO_BASE)
                go = GO_TARGET;
        } else {
            if (group->rootState == cEmGroupInfo::UNIT_WALK) {
                go = GO_EVENT_ROOT;
                capVu0UnitVector(to);
                targetOn = 1;
            } else {
                go = GO_BASE;
                targetOn = 0;
            }
        }
        switch (go) {
        case GO_TARGET:
            copyVec(targetPos, to);
            targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
            if (SearchRoot(to) == 1) {
                if (emflg & EMFLG_FRIEND) {
                    emBaseFlg |= EMBASEFLG_STAY;
                    targetDist = 0.0f;
                } else {
                    go = GO_BASE;
                }
            }
            break;
        case GO_EVENT_ROOT:
            Search_EventRoot();
            copyVec(targetPos, to);
            targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
            emBaseFlg |= EMBASEFLG_EVENT_ROOT;
            break;
        }
        if (go == GO_BASE) {
            emBaseFlg |= EMBASEFLG_STAY;
            copyVec(targetPos, basePos);
            targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
            if (SearchRoot(basePos) == 1) {
                copyVec(targetPos, getWorldPos());
                targetDist = 0.0f;
            }
        }
    } else {
        target = NULL;
    }
    if (PlCtrl.pPl->hp == -1) {
        emBaseFlg |= EMBASEFLG_STAY;
        emBaseFlg &= ~EMBASEFLG_ROOT;
        copyVec(targetPos, getWorldPos());
        targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
    }
    guardWait--;
    if (devilTimer > 0)
        guardWait -= 4;
    if (guardWait < 0)
        guardWait = 0;
    if (target && target != PlCtrl.pPl)
        guardWait = 1200;
}

int cEnemyHuman::emSearchBlockCk(f32 *p, int range)
{
    int no = EmCtrl.getBlockNo(p);
    int x = no % BLOCK_LINE_NUM;
    int z = no / BLOCK_LINE_NUM;
    int baseX = baseBlockNo % BLOCK_LINE_NUM;
    int baseZ = baseBlockNo / BLOCK_LINE_NUM;

    if (x < baseX - range)
        return 0;
    if (x > baseX + range)
        return 0;
    if (z < baseZ - range)
        return 0;
    return z <= baseZ + range;
}

void cEnemyHuman::EH_call_Timing_SE(u32 bankNo, u32 no, f32 *p, u32 interval)
{
    u32 now = Sys.vsyncCount;

    if (vsyncCount + interval < now) {
        SndSE.seReq3D(bankNo, no, p, 0, 0, 0, 0);
        vsyncCount = now;
    }
}

void cEnemyHuman::changeGroupManager()
{
    cEnemyHuman *leader = getGroupMemberPtr();

    if (leader) {
        leader->groupManager = NULL;
        for (s8 i = 0; i < GROUP_MEMBER_MAX; i++) {
            cEnemyHuman *em = groupMember[i];
            if (leader == em) {
                leader->groupMember[i] = NULL;
                leader->group->leaderNo = i + 1;
            } else {
                leader->groupMember[i] = em;
                if (em)
                    em->groupManager = leader;
            }
        }
    }
}

void cEnemyHuman::setGroupManagerPtr_2(cEnemyHuman *em)
{
    groupManager = em;
    if (em)
        em->setGroupMemberPtr(this);
}

void cEnemyHuman::allClearGroupMemberPtr()
{
    for (int i = 0; i < GROUP_MEMBER_MAX; i++)
        groupMember[i] = NULL;
}

cEnemyHuman *cEnemyHuman::getGroupMemberPtr()
{
    for (s8 i = 0; i < GROUP_MEMBER_MAX; i++) {
        if (groupMember[i] && !groupMember[i]->isEmDie())
            return groupMember[i];
    }
    return NULL;
}

cEnemyHuman *cEnemyHuman::getGroupMemberPtr(s8 no)
{
    if (no >= GROUP_MEMBER_MAX)
        return NULL;
    if (groupMember[no] && !groupMember[no]->isEmDie())
        return groupMember[no];
    return NULL;
}

void cEnemyHuman::setGroupMemberPtr(cEnemyHuman *em)
{
    for (s8 i = 0; i < GROUP_MEMBER_MAX; i++) {
        if (groupMember[i] == NULL) {
            groupMember[i] = em;
            break;
        }
    }
}

void cEnemyHuman::ckCamDist()
{
    VEC camPos;
    VEC emPos;

    copyVec(emPos, pos);
    copyVec(camPos, CamWork.get_pos());
    camPos[1] = 0.0f;
    emPos[1] = 0.0f;
    camDist = capVu0LengthAB(emPos, camPos);
}

void cEnemyHuman::gamanDm()
{
    gamanAng *= 0.98f;
    if (gamanAng < 0.01f)
        return;

    cParts *parts = getPartsPtr(gamanPartsNo);
    cParts *parent = parts->parent;
    MTX rot;
    VEC trans;
    MTX inv;
    f32 (*mat)[4] = parts->getWMat2();

    copyVec(trans, mat[3]);
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixZ(rot, rot, gamanAng);
    capVu0MulMatrix2(mat, rot, mat);
    copyVec(mat[3], trans);
    mat = parent->getWMat2();
    copyMtx(inv, mat);
    sceVu0ScaleVector(inv[0], inv[0], 1.0f / cParts::scale[0]);
    sceVu0ScaleVector(inv[1], inv[1], 1.0f / cParts::scale[1]);
    sceVu0ScaleVector(inv[2], inv[2], 1.0f / cParts::scale[2]);
    sceVu0InversMatrix(inv, inv);
    mat = parts->getWMat2();
    sceVu0ScaleVector(mat[0], mat[0], 1.0f / cParts::scale[0]);
    sceVu0ScaleVector(mat[1], mat[1], 1.0f / cParts::scale[1]);
    sceVu0ScaleVector(mat[2], mat[2], 1.0f / cParts::scale[2]);
    copyVec(trans, parts->getLMat2()[3]);
    capVu0MulMatrix2(parts->getLMat2(), inv, mat);
    copyVec(parts->getLMat2()[3], trans);
    PartsWorldCalc();
}

/* A hit has an attribute: starts its effect and does what it does. Fire burns for 180 frames, ice freezes, darkness gives
   the attacker health, thunder also hits those of the same side nearby. Nothing happens if the hit does no harm. */
void cEnemyHuman::zokusei_mark_eff_call()
{
    if ((emflg & EMFLG_FRIEND) ? (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_FRIEND) : (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_ENEMY))
        return;
    if (emType == EM_TYPE_MACHINE && dm.atk.attr != ATK_CK_WORK::ATK_ATTR_DARK)
        return;
    if (dm.atk.attr == ATK_CK_WORK::ATK_ATTR_FIRE) {
        attrEffTimer = 180;
        emBaseFlg |= EMBASEFLG_ATTR_EFF;
        if (!(emBaseFlg & EMBASEFLG_CLIP)) {
            if (emType == EM_TYPE_MACHINE) {
                effect_sys.emi_set(EFF_FIRE, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                effect_sys.emi_set(EFF_FIRE_START, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
            } else {
                effect_sys.emi_set(EFF_FIRE, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                effect_sys.emi_set(EFF_FIRE_START, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
            }
        }
        EmCtrl.call_DmCheck_SE(pos, EmCtrl.dmSeBankNo, DM_SE_FIRE, 0);
        attrEff = ATK_CK_WORK::ATK_ATTR_FIRE;
        if (dm.emflg & EMFLG_PL)
            fireKill = 1;
        else
            fireKill = 0;
    }
    if (dm.atk.attr == ATK_CK_WORK::ATK_ATTR_ICE) {
        emBaseFlg |= EMBASEFLG_ATTR_EFF;
        if (!(dm.emflg & EMFLG_PL)) {
            if (hp > 0) {
                if (hp > ATTR_DAMAGE)
                    lifeDownSet(ATTR_DAMAGE);
                else
                    lifeDownSet(hp - 1);
            }
        } else {
            lifeDownSet(ATTR_DAMAGE);
        }
        EmCtrl.call_DmCheck_SE(pos, EmCtrl.dmSeBankNo, DM_SE_ICE, 0);
        /* it was frozen already: the ice breaks */
        if (attrEff == ATK_CK_WORK::ATK_ATTR_ICE) {
            motStopTimer = 0;
            emBaseFlg &= ~EMBASEFLG_ATTR_EFF;
            if (!(emBaseFlg & EMBASEFLG_CLIP)) {
                if (emType == EM_TYPE_MACHINE) {
                    effect_sys.emi_set(EFF_ICE_BREAK, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                } else {
                    effect_sys.emi_set(EFF_ICE_BREAK, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                }
            }
            attrEffTimer = -1;
            attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
            emBaseFlg &= ~EMBASEFLG_ATTR_EFF;
        } else {
            attrEff = ATK_CK_WORK::ATK_ATTR_ICE;
            if (!(*getEmBaseFlg() & EMBASEFLG_GAMAN) && (*getEmBaseFlg() & EMBASEFLG_GROUND)) {
                if (dm.atk.param.flag & ATK_PARAM::ATK_PARAM_BLOCK_TIME) {
                    attrEffTimer = dm.atk.param.blockTime;
                    set_motStopTimer(dm.atk.param.blockTime);
                } else {
                    attrEffTimer = 20;
                    set_motStopTimer(20);
                }
                if (!(emBaseFlg & EMBASEFLG_CLIP)) {
                    if (emType == EM_TYPE_MACHINE) {
                        effect_sys.emi_set(EFF_ICE, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                    } else {
                        effect_sys.emi_set(EFF_ICE, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                    }
                }
            } else {
                attrEffTimer = 1;
                if (!(emBaseFlg & EMBASEFLG_CLIP)) {
                    if (emType == EM_TYPE_MACHINE) {
                        effect_sys.emi_set(EFF_ICE_BREAK, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                    } else {
                        effect_sys.emi_set(EFF_ICE_BREAK, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                    }
                }
            }
        }
    }
    if (dm.atk.attr == ATK_CK_WORK::ATK_ATTR_DARK) {
        emBaseFlg |= EMBASEFLG_ATTR_EFF;
        attrEffTimer = 1;
        if (dm.atk.kind != ATK_CK_WORK::ATK_KIND_SUITORI) {
            if (!(emBaseFlg & EMBASEFLG_CLIP)) {
                if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK) {
                    if (isEmDie() && dieTime == 0) {
                        EmCtrl.call_DmCheck_SE(pos, EmCtrl.dmSeBankNo, DM_SE_DARK, 0);
                        if (emType == EM_TYPE_MACHINE) {
                            effect_sys.emi_set(EFF_DARK, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                        } else {
                            effect_sys.emi_set(EFF_DARK, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                        }
                    }
                } else {
                    EmCtrl.call_DmCheck_SE(pos, EmCtrl.dmSeBankNo, DM_SE_DARK, 0);
                    if (emType == EM_TYPE_MACHINE) {
                        effect_sys.emi_set(EFF_DARK, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                    } else {
                        effect_sys.emi_set(EFF_DARK, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                    }
                }
            }
            if (dm.emflg & EMFLG_PL) {
                if (dieTime == 0) {
                    if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK)
                        PlCtrl.pPl->addDarkHitHP(DARK_HIT_HP_WEAK);
                    else
                        PlCtrl.pPl->addDarkHitHP(DARK_HIT_HP);
                }
            } else {
                int found = 0;
                for (u32 i = 0; i < EmCtrl.actGroupNum; i++) {
                    cEmGroupInfo::EM_GROUP_INFO *info = EmCtrl.actGroup[i];
                    for (u32 j = 0; j < info->infoNum; j++) {
                        if (info->info[j].emId == dm.uniqueId) {
                            if (info->info[j].em) {
                                if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK)
                                    info->info[j].em->addDarkHitHP(DARK_HIT_HP_WEAK);
                                else
                                    info->info[j].em->addDarkHitHP(DARK_HIT_HP);
                            }
                            found = 1;
                            break;
                        }
                    }
                    if (found == 1)
                        break;
                }
            }
        } else {
            if (dm.emflg & EMFLG_PL) {
                if (dieTime == 0) {
                    if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK)
                        PlCtrl.pPl->addDarkHitHP(DARK_HIT_HP_WEAK);
                    else
                        PlCtrl.pPl->addDarkHitHP(DARK_HIT_HP);
                }
            } else {
                int found = 0;
                for (u32 i = 0; i < EmCtrl.actGroupNum; i++) {
                    cEmGroupInfo::EM_GROUP_INFO *info = EmCtrl.actGroup[i];
                    for (u32 j = 0; j < info->infoNum; j++) {
                        if (info->info[j].emId == dm.uniqueId) {
                            cEnemyHuman *em = info->info[j].em;
                            if (em) {
                                if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK)
                                    em->addDarkHitHP(DARK_HIT_HP_WEAK);
                                else
                                    em->addDarkHitHP(DARK_HIT_HP);
                            }
                            break; /* found stays 0 here, so the other groups are searched too */
                        }
                    }
                    if (found == 1)
                        break;
                }
            }
        }
        attrEff = ATK_CK_WORK::ATK_ATTR_DARK;
    }
    if (dm.atk.attr == ATK_CK_WORK::ATK_ATTR_THUNDER) {
        attrEffTimer = 1;
        emBaseFlg |= EMBASEFLG_ATTR_EFF;
        EmCtrl.call_DmCheck_SE(pos, EmCtrl.dmSeBankNo, DM_SE_THUNDER, 0);
        if (!(emBaseFlg & EMBASEFLG_CLIP)) {
            if (emType == EM_TYPE_MACHINE) {
                effect_sys.emi_set(EFF_THUNDER, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
            } else {
                effect_sys.emi_set(EFF_THUNDER, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
            }
        }
        attrEff = ATK_CK_WORK::ATK_ATTR_THUNDER;
        if (!(dm.emflg & EMFLG_PL)) {
            if (hp > 0) {
                if (hp > ATTR_DAMAGE)
                    lifeDownSet(ATTR_DAMAGE);
                else
                    lifeDownSet(hp - 1);
            }
        } else {
            lifeDownSet(ATTR_DAMAGE);
        }
        /* the thunder spreads to characters of the same side nearby */
        u32 flagOld = emflg;
        ATK_CK_WORK atk;
        atk.range = 20.0f;
        atk.no = 1;
        atk.type = ATK_CK_WORK::ATK_TYPE_THUNDER;
        if (emflg & EMFLG_ENEMY) {
            if (dm.emflg & EMFLG_PL)
                emflg |= EMFLG_PL_WEP;
            atk.flag = ATK_CK_WORK::ATK_FLAG_NO_COMBO | ATK_CK_WORK::ATK_FLAG_NO_DEFENCE | ATK_CK_WORK::ATK_FLAG_PASS_FRIEND |
                       ATK_CK_WORK::ATK_FLAG_PASS_PL;
        } else {
            emflg |= EMFLG_ENEMY;
            atk.flag = ATK_CK_WORK::ATK_FLAG_NO_COMBO | ATK_CK_WORK::ATK_FLAG_NO_DEFENCE | ATK_CK_WORK::ATK_FLAG_PASS_ENEMY;
        }
        atk.attr = ATK_CK_WORK::ATK_ATTR_4;
        atk.se = ATK_CK_WORK::ATK_SE_THUNDER;
        atk.kind = ATK_CK_WORK::ATK_KIND_RENDA;
        atk.power = 300.0f;
        atk.basaraUpTime = 0;
        Attack_ck(*this, getWorldPos(), getWorldPos(), atk);
        emflg = flagOld;
    }
    if (dm.atk.attr == ATK_CK_WORK::ATK_ATTR_4) {
        attrEffTimer = 1;
        emBaseFlg |= EMBASEFLG_ATTR_EFF;
        if (!(emBaseFlg & EMBASEFLG_CLIP)) {
            if (emType == EM_TYPE_MACHINE) {
                effect_sys.emi_set(EFF_ATTR_4, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
            } else {
                effect_sys.emi_set(EFF_ATTR_4, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
            }
        }
        attrEff = ATK_CK_WORK::ATK_ATTR_4;
    }
}

/* The effect of an attribute while it lasts: fire takes some health every frame and kills only with fireKill, ice breaks at the end. */
void cEnemyHuman::zokusei_mark_eff_move()
{
    if (!(emBaseFlg & EMBASEFLG_ATTR_EFF)) {
        attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
        return;
    }
    attrEffTimer--;
    switch (attrEff) {
    case ATK_CK_WORK::ATK_ATTR_FIRE:
        if (attrEffTimer <= 0) {
            attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
            emBaseFlg &= ~EMBASEFLG_ATTR_EFF;
        }
        if (fireKill == 0) {
            if (hp > 10)
                lifeDownSet(5);
        } else if (hp > 5) {
            lifeDownSet(5);
        } else if (!isEmDie()) {
            dm.isHit = 1;
            dm.emflg = EMFLG_PL;
            dm.effAng = Adjust_theta(ang[1]);
            dm.atk.flag |= ATK_CK_WORK::ATK_FLAG_KILL | ATK_CK_WORK::ATK_FLAG_NO_COMBO | ATK_CK_WORK::ATK_FLAG_NO_GUARD;
            dm.atk.no = 1;
            dm.atk.power = 0.0f;
            dm.atk.basaraUpTime = 0;
            dm.atk.kind = ATK_CK_WORK::ATK_KIND_WEAK;
            dm.atk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
            dm.atk.se = ATK_CK_WORK::ATK_SE_NONE;
            setDmCnt(0);
        }
        if (!(emBaseFlg & EMBASEFLG_CLIP) && isShow()) {
            if ((Game.get_pRoom()->gameNonStopCnt & 7) == 0)
                effect_sys.emi_set(EFF_FIRE, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0, cEFF_SYSTEM::EFF_KIND_3, 0, 0);
        }
        break;
    case ATK_CK_WORK::ATK_ATTR_ICE:
        if (attrEffTimer <= 0) {
            emBaseFlg &= ~EMBASEFLG_ATTR_EFF;
            if (!(emBaseFlg & EMBASEFLG_CLIP))
                effect_sys.emi_set(EFF_ICE_BREAK, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
            EmCtrl.call_DmCheck_SE(pos, EmCtrl.dmSeBankNo, DM_SE_ICE_BREAK, 0);
            attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
        }
        break;
    default:
        if (attrEffTimer <= 0) {
            emBaseFlg &= ~EMBASEFLG_ATTR_EFF;
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_KIND_3, NULL, this, 0);
            attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
        }
        break;
    }
}

void cEnemyHuman::umaMaeProc()
{
    if (uma && !uma->ckUmaOri()) {
        pos[0] = 0.0f;
        pos[1] = 1.5f;
        pos[2] = 1.0f;
        ang[0] = 0.0f;
        ang[1] = 0.0f;
        ang[2] = 0.0f;
        EmCtrl.EmMoveCore(uma);
    }
    if (emBaseFlg & EMBASEFLG_YUKIDAMA) {
        if (emflgOld & EMFLG_MOVED) {
            attachParent(onMatObj, onMatPartsNo);
            pos[0] = 0.0f;
            pos[1] = 0.0f;
            pos[2] = 0.0f;
            ang[0] = 0.0f;
            ang[1] = 0.0f;
            ang[2] = 0.0f;
        } else {
            yukidamaEndSet();
        }
    }
    if (emBaseFlg & EMBASEFLG_SUITORI) {
        if (emflgOld & EMFLG_MOVED) {
            pos[0] = 0.0f;
            pos[1] = -11.0f;
            pos[2] = 12.0f;
            ang[0] = 0.0f;
            ang[1] = 0.0f;
            ang[2] = 0.0f;
            attachParent(onMatObj, onMatPartsNo);
        } else {
            suitoriEndSet();
        }
    }
}

void cEnemyHuman::yukidamaEndSet()
{
    pos[0] = getWMat2()[3][0];
    pos[1] = getWMat2()[3][1];
    pos[2] = getWMat2()[3][2];
    ang[0] = 0.0f;
    ang[1] = atan2f(getWMat2()[2][0], getWMat2()[2][2]);
    ang[2] = 0.0f;
    ang[3] = 1.0f;
    if (onMatObj) {
        pos[0] = ((cObjMove *)onMatObj)->oldPos[0];
        pos[1] = ((cObjMove *)onMatObj)->oldPos[1];
        pos[2] = ((cObjMove *)onMatObj)->oldPos[2];
    }
    detachParent();
    onMatFlag = NULL;
    onMatObj = NULL;
    onMatPartsNo = 0;
    copyVec(oldPos, pos);
    emBaseFlg &= ~EMBASEFLG_YUKIDAMA;
    emBaseFlg &= ~EMBASEFLG_ON_MAT;
    emBaseFlg &= ~EMBASEFLG_FIXED;
    emflg &= ~EMFLG_ALWAYS_MOVE;
    PartsInit();
}

void cEnemyHuman::yukidamaStartSet()
{
}

void cEnemyHuman::suitoriEndSet()
{
    pos[0] = getWMat2()[3][0];
    pos[1] = getWMat2()[3][1];
    pos[2] = getWMat2()[3][2];
    ang[0] = 0.0f;
    ang[1] = atan2f(getWMat2()[2][0], getWMat2()[2][2]);
    ang[2] = 0.0f;
    ang[3] = 1.0f;
    copyVec(oldPos, pos);
    detachParent();
    onMatFlag = NULL;
    onMatObj = NULL;
    onMatPartsNo = 0;
    PartsInit();
    emBaseFlg &= ~EMBASEFLG_SUITORI;
    emBaseFlg &= ~EMBASEFLG_ON_MAT;
    emBaseFlg &= ~EMBASEFLG_FIXED;
    emflg &= ~EMFLG_ALWAYS_MOVE;
}

void cEnemyHuman::suitoriStartSet()
{
}

void cEnemyHuman::umaAtoProc()
{
    if (uma && !uma->ckUmaOri()) {
        pos[0] = uma->getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][0];
        pos[1] = uma->pos[1] + 4.8f;
        pos[2] = uma->getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][2];
        oldPos[0] = uma->getPartsPtr(UMA_PARTS_SEAT)->get_oldWMat()[3][0];
        oldPos[1] = uma->pos[1] + 4.8f;
        oldPos[2] = uma->getPartsPtr(UMA_PARTS_SEAT)->get_oldWMat()[3][2];
        ang[0] = uma->ang[0];
        ang[1] = uma->ang[1];
        ang[2] = uma->ang[2];
    }
    if (emBaseFlg & EMBASEFLG_YUKIDAMA) {
        copyVec(pos, getWMat2()[3]);
        copyVec(oldPos, get_oldWMat()[3]);
        ang[0] = 0.0f;
        ang[1] = atan2f(getWMat2()[2][0], getWMat2()[2][2]);
        ang[2] = 0.0f;
        ang[3] = 1.0f;
        detachParent();
    }
    if (emBaseFlg & EMBASEFLG_SUITORI) {
        copyVec(pos, getWMat2()[3]);
        copyVec(oldPos, get_oldWMat()[3]);
        ang[0] = 0.0f;
        ang[1] = atan2f(getWMat2()[2][0], getWMat2()[2][2]);
        ang[2] = 0.0f;
        ang[3] = 1.0f;
        detachParent();
    }
}

void cEnemyHuman::kageDispSet(u8)
{
}

void cEnemyHuman::groupSetPlOkkake()
{
    for (u32 i = 0; i < get_Group()->infoNum; i++) {
        if (get_Group()->info[i].em)
            *get_Group()->info[i].em->getEmBaseFlg() |= EMBASEFLG_PL_OKKAKE;
    }
}

void cEnemyHuman::hit_mark_eff_call()
{
    if (emBaseFlg & EMBASEFLG_CLIP)
        return;

    VEC effAng;
    VEC lastAng;

    effAng[0] = 0.0f;
    effAng[1] = dm.effAng;
    effAng[2] = 0.0f;
    effAng[3] = 1.0f;

    if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_MARK) {
        if (dm.atk.attr == ATK_CK_WORK::ATK_ATTR_NONE)
            effect_sys.emi_set(EFF_HIT_NO_MARK, NULL, NULL, partsMat(getPartsPtr(0)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
    } else if (isEmDie()) {
        if (dieTime == 0) {
            effect_sys.emi_set(EFF_LAST_HIT, NULL, NULL, partsMat(getPartsPtr(1)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
            if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK) {
                lastAng[0] = -PI / 4.0f;
                lastAng[1] = 0.0f;
                lastAng[2] = 0.0f;
                lastAng[3] = 1.0f;
                effect_sys.emi_set(EFF_LAST_HIT_PL, NULL, lastAng, partsMat(getPartsPtr(0)), PlCtrl.pPl, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
            }
        }
    } else if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL) {
        effect_sys.emi_set(EFF_CRITICAL, NULL, NULL, partsMat(getPartsPtr(0)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
    } else if (dm.emflg & EMFLG_PL) {
        if (dm.atk.attr == ATK_CK_WORK::ATK_ATTR_NONE) {
            if (basaraUpTime != 0 && dm.atk.type != ATK_CK_WORK::ATK_TYPE_L2) {
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(1)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                if (check_EmPl() && basaraUpTime)
                    return;
            } else {
                effect_sys.emi_set(EFF_COM_HIT, NULL, NULL, partsMat(getPartsPtr(1)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
            }
        }
    } else if (dm.atk.attr == ATK_CK_WORK::ATK_ATTR_NONE) {
        effect_sys.emi_set(EFF_COM_HIT, NULL, NULL, partsMat(getPartsPtr(1)), this, 0, cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
    }
}

void cEnemyHuman::addDarkHitHP(int add)
{
    if (check_EmPl() == 0) {
        dynamic_cast<cPl *>(this)->hpAddDarkWepHit(add);
    } else {
        hp += add;
        if (hp > initHp)
            hp = initHp;
    }
}

void cEnemyHuman::setOnMat(cObj *obj, u32 partsNo, f32 *, f32 *, u8 *flag)
{
    onMatFlag = flag;
    onMatObj = obj;
    onMatPartsNo = partsNo;
}

void cEnemyHuman::setYukidama(cObj *obj, u32 partsNo, u8 *flag)
{
    switch (emType) {
    case EM_TYPE_SHIELD:
    case EM_TYPE_IWA:
    case EM_TYPE_HAMMER:
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
    case EM_TYPE_BOMB:
    case EM_TYPE_MACHINE:
    case EM_TYPE_OBJECT:
    case EM_TYPE_KIBA:
    case EM_TYPE_DEMOLITION:
    case EM_TYPE_DENREI:
    case EM_TYPE_UMA:
    case EM_TYPE_EMPL:
        return;
    }
    if (isEmDie())
        return;

    VEC zero = {0.0f, 0.0f, 0.0f, 1.0f};
    setOnMat(obj, partsNo, zero, zero, flag);
    emBaseFlg |= EMBASEFLG_YUKIDAMA;
    emBaseFlg |= EMBASEFLG_ON_MAT | EMBASEFLG_FIXED;
    emflg |= EMFLG_ALWAYS_MOVE;
}

/* Attaches it to obj, whose attack drains its health. 0 = not possible: a type that is too large or special, dead, or a wall between them. */
int cEnemyHuman::setSuitori(cObj *obj, u32 partsNo, u8 *flag)
{
    switch (emType) {
    case EM_TYPE_SHIELD:
    case EM_TYPE_IWA:
    case EM_TYPE_HAMMER:
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
    case EM_TYPE_BOMB:
    case EM_TYPE_MACHINE:
    case EM_TYPE_OBJECT:
    case EM_TYPE_KIBA:
    case EM_TYPE_DEMOLITION:
    case EM_TYPE_DENREI:
    case EM_TYPE_UMA:
    case EM_TYPE_EMPL:
        return 0;
    }
    if (isEmDie())
        return 0;

    VEC ofs = {0.0f, 0.0f, 20.0f, 1.0f};
    VEC end;
    VEC start;
    u32 hit;
    cObj *top = cObj::get_pParentObj(obj);

    if (top) {
        cObj *last;
        do {
            last = top;
            top = cObj::get_pParentObj(top);
        } while (top);
        top = last;
    } else {
        top = obj;
    }
    sceVu0ApplyMatrix(end, obj->getWMat2()[0], ofs);
    copyVec(start, top->pos);
    end[1] += 1.0f;
    start[1] += 1.0f;
    cAD.HitCheck(hit, start, end, ATARI_WALL, 0, 0, NULL, NULL);
    if (hit)
        return 0;
    setOnMat(obj, partsNo, ofs, ofs, flag);
    emBaseFlg |= EMBASEFLG_SUITORI;
    emBaseFlg |= EMBASEFLG_ON_MAT | EMBASEFLG_FIXED;
    emflg |= EMFLG_ALWAYS_MOVE;
    return 1;
}

f32 cEnemyHuman::get_Vu0LengthAB(f32 *a, f32 *b)
{
    VEC flatA;
    VEC flatB;

    copyVec(flatA, a);
    copyVec(flatB, b);
    flatA[1] = 0.0f;
    flatB[1] = 0.0f;
    return capVu0LengthAB(flatA, flatB);
}

void cEnemyHuman::moveBasaraUpTimer()
{
    if (basaraUpTime > 0) {
        basaraUpTime--;
        if (basaraUpTime > 0) {
            basaraUpKeizokuTime++;
            return;
        }
    }
    basaraUpKeizokuTime = 0;
}
