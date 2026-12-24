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
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
    attackNum = 3;
    keep_AttackTbl(3);
    attackPosScaleType = 0;
    setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 5.0f);
    setAttackTbl(this, 1, 0, 5.0f, 0.0f, 0.0f, 15.0f);
    setAttackTbl(this, 2, 0, 20.0f, 0.0f, 0.0f, 40.0f);
    zanzouEffCallPartsNum = 1;
    wepAtkSeNo[0][0] = 0;
    wepAtkSeNo[0][1] = 1;
    /* FAKE: overwritten at once; without it the constants 2, 4, 6 and 7 get other registers */
    wepAtkSeNo[0][2] = 4;
    wepAtkSeNo[0][2] = 2;
    wepAtkSeNo[0][3] = 3;
    wepAtkSeNo[0][4] = 4;
    wepAtkSeNo[0][5] = 5;
    wepAtkSeNo[0][6] = 6;
    wepAtkSeNo[0][7] = 7;
    hitNum = 5;
}

void cPlWep0301::Release()
{
    commonRelease();
}

void cPlWep0301::r0_init()
{
    rno0 = 1;
}

void cPlWep0301::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    if (attackPosScaleType == 15 && (parentPl->equipFlag & PL_EQUIPFLG_4000)) {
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
