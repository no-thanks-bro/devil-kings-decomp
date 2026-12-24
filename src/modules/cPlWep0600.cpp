#include "cObj.h"
#include "cPlWep0600.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "include_asm.h"

cPlWep0600::cPlWep0600()
{
}

cPlWep0600::~cPlWep0600()
{
}

void cPlWep0600::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, 8);
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = 0;
    setAttackTbl(this, 0, 0, 10.0f, 0.0f, 8.0f, 10.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = 0x3C;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = 0x3C;
    wepAtkSeNo[0][0] = 0;
    wepAtkSeNo[0][1] = 1;
    wepAtkSeNo[0][2] = 2;
    wepAtkSeNo[0][3] = 3;
    wepAtkSeNo[0][4] = 4;
    wepAtkSeNo[0][5] = 5;
    wepAtkSeNo[0][6] = 6;
    wepAtkSeNo[0][7] = 7;
    hitNum = 0;
}

void cPlWep0600::Release()
{
    commonRelease();
}

void cPlWep0600::r0_init()
{
    rno0 = 1;
}

INCLUDE_ASM(attackPosScale__10cPlWep0600UiRA3_fR11ATK_CK_WORK);

INCLUDE_ASM(plWepCk__10cPlWep0600);

INCLUDE_ASM(attack__10cPlWep0600);
