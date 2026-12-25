/* The gun of cPl03, in his left hand: his second attack hits with it. */
#include "cObj.h"
#include "cPlWep0301.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "main.h"

cPlWep0301::cPlWep0301()
{
}

cPlWep0301::~cPlWep0301()
{
}

void cPlWep0301::Initialize()
{
    int no = 0;

    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
    attackNum = 3;
    keep_AttackTbl(3);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, no++, 0, 5.0f, 0.0f, 0.0f, 5.0f);
    setAttackTbl(this, no++, 0, 5.0f, 0.0f, 0.0f, 15.0f);
    setAttackTbl(this, no++, 0, 20.0f, 0.0f, 0.0f, 40.0f);
    zanzouEffCallPartsNum = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    hitSe = 5;
}

void cPlWep0301::Release()
{
    commonRelease();
}

void cPlWep0301::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* PL_EQUIPFLG_L2_STRONG gives the second attack a longer range. */
void cPlWep0301::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_L2 && (parentPl->equipFlag & PL_EQUIPFLG_L2_STRONG)) {
        switch (no) {
        case 0:
            pos[2] = 6.0f;
            work.range = 6.0f;
            break;
        case 1:
            pos[2] = 18.0f;
            work.range = 6.0f;
            break;
        case 2:
            pos[2] = 48.0f;
            work.range = 24.0f;
            break;
        }
    }
}
