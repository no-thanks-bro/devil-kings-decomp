#include "cObj.h"
#include "cPlWep0200.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "include_asm.h"

cPlWep0200::cPlWep0200()
{
}

cPlWep0200::~cPlWep0200()
{
}

INCLUDE_ASM(Initialize__10cPlWep0200);

void cPlWep0200::Release()
{
    commonRelease();
}

void cPlWep0200::r0_init()
{
    rno0 = 1;
}

INCLUDE_ASM(attackPosScale__10cPlWep0200UiRA3_fR11ATK_CK_WORK);

INCLUDE_ASM(plWepCk__10cPlWep0200);

INCLUDE_ASM(attack__10cPlWep0200);

INCLUDE_ASM(r0_ATK0__10cPlWep0200);

INCLUDE_ASM(r0_ATK1__10cPlWep0200);
