/* The two scythes of cPl10; weapon 5: a knife and a fork. */
#include "cObj.h"
#include "cPlWep1000.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cPl10.h"
#include "caplib.h"
#include "libgraph.h"
#include "main.h"

enum
{
    EFF_ZANZOU = 0x244
};

cPlWep1000::cPlWep1000()
{
}

cPlWep1000::~cPlWep1000()
{
}

void cPlWep1000::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    if (wepNo != 0)
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
    else
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    attackNum = 2;
    keep_AttackTbl(2);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 8.0f, 0.0f, 0.0f, 12.0f);
    setAttackTbl(this, 1, 0, 6.0f, 0.0f, 0.0f, 6.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = EFF_ZANZOU;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    hitSe = 1;
}

void cPlWep1000::Release()
{
    commonRelease();
}

void cPlWep1000::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* Like cPlWep::attack(), but without the larger range for the AI; and an attack of the kind ATK_KIND_SUITORI starts to drain
   the health of one of the enemies it hits, the first with which setSuitori() succeeds. */
void cPlWep1000::attack()
{
    if (!(wepFlag & WEP_FLAG_ATTACK))
        return;
    for (u32 i = 0; i < attackNum; i++) {
        ATK_CK_WORK work;
        VEC oldPos;
        VEC pos;
        int type;
        int step;

        if (wepStatus & WEP_STATUS_OWN_ATTACK) {
            type = ownAttackType;
            step = ownAttackStep;
        } else {
            type = parentPl->get_nowAttackType();
            step = parentPl->get_attackStep();
        }
        parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)type, step, hitSe);
        cParts *parts = getPartsPtr(attackPartsNo[i]);
        copyVec(pos, attackPos[i]);
        if (attackPosScaleType != cPl::ATTACK_POS_SCALE_TYPE_L)
            attackPosScale(i, pos, work);
        sceVu0ApplyMatrix(oldPos, parts->get_oldLMat()[0], pos);
        sceVu0ApplyMatrix(pos, parts->getWMat2()[0], pos);
        if (Attack_ck(*this, pos, oldPos, work)) {
            parentPl->plStatus |= PL_STATUS_ATK_HIT;
            parentPl->setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
            if (parentPl->getAttackKind((cPl::CPL_ATK_TYPE)type, step - 1) == ATK_CK_WORK::ATK_KIND_SUITORI) {
                cPl10 *pl = dynamic_cast<cPl10 *>(parentPl);

                for (u16 j = 0; j < atkHitEmNum; j++) {
                    if (((cEnemyHuman *)getAtkHitEmPtr(j))->setSuitori(this, 0, pl->get_sui_end_flag())) {
                        parentPl->ckPlFlagBits |= cPl10::CK_DRAIN_HIT;
                        break;
                    }
                }
            }
        }
    }
}

void cPlWep1000::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        switch (no) {
        case 0:
            pos[2] = 15.0f;
            work.range = 9.0f;
            break;
        case 1:
            pos[2] = 6.0f;
            work.range = 7.0f;
            break;
        }
        break;
    }
}
