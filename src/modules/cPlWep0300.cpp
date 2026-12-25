#include "cObj.h"
#include "cPlWep0300.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "main.h"

enum
{
    EFF_ZANZOU = 0x75
};

cPlWep0300::cPlWep0300()
{
}

cPlWep0300::~cPlWep0300()
{
}

void cPlWep0300::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    attackNum = 2;
    keep_AttackTbl(2);
    attackPosScaleType = 0;
    setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 5.0f);
    setAttackTbl(this, 1, 0, 5.0f, 0.0f, 0.0f, 15.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = 0xFFFFFFFF;
    wepAtkSeNo[0][0] = 0;
    wepAtkSeNo[0][1] = 1;
    wepAtkSeNo[0][2] = 2;
    wepAtkSeNo[0][3] = 3;
    wepAtkSeNo[0][4] = 4;
    wepAtkSeNo[0][5] = 5;
    wepAtkSeNo[0][6] = 6;
    wepAtkSeNo[0][7] = 7;
    hitSe = 0;
}

void cPlWep0300::Release()
{
    commonRelease();
}

void cPlWep0300::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0300::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 5.0f);
        setAttackTbl(this, 1, 0, 5.0f, 0.0f, 0.0f, 15.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_H:
        setAttackTbl(this, 0, 0, 15.0f, 0.0f, 0.0f, 5.0f);
        setAttackTbl(this, 1, 0, 15.0f, 0.0f, 0.0f, 15.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA2:
        setAttackTbl(this, 0, 0, 35.0f, 20.0f, -24.0f, 0.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA5:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            setAttackTbl(this, 0, 0, 8.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            break;
        case 2:
            setAttackTbl(this, 0, 0, 12.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA0:
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA1:
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA3:
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA4:
        break;
    }
}

void cPlWep0300::plWepCk()
{
    if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_L
        || attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_RYUHA0) {
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 5.0f);
            setAttackTbl(this, 1, 0, 5.0f, 0.0f, 0.0f, 15.0f);
            break;
        case 8:
            setAttackTbl(this, 0, 0, 16.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            break;
        }
    }
}
