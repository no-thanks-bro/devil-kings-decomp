/* One of the small angels that fly around cPl11 as armour in his special attack 4. */
#include "cObj.h"
#include "cPlWep1107.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cPl11.h"
#include "caplib.h"
#include "global.h"

/* rno1 */
enum
{
    R1_ARMOR_HIDE,
    R1_ARMOR_START_INIT,
    R1_ARMOR_START,
    R1_ARMOR_LOOP_INIT,
    R1_ARMOR_LOOP
};

/* One motion for each piece */
enum
{
    MOT_LOOP = 0,
    MOT_START = 5
};

enum
{
    EFF_ARMOR = 0x282,
    EFF_ARMOR_BREAK = 0x283
};

cPlWep1107::cPlWep1107()
{
}

cPlWep1107::~cPlWep1107()
{
}

void cPlWep1107::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attackNum = 0;
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_COM_SHOT;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = EFF_COM_SHOT;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 34;
    hitSe = 9;
}

void cPlWep1107::Release()
{
    commonRelease();
}

void cPlWep1107::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* A piece of the armour: hidden until the player has the armour and at least subKind + 1 pieces are left, then it appears
   and stays around him. */
void cPlWep1107::r0_move()
{
    if (parentPl->rno1 == PL_RNO1_EVENT) {
        Hide();
        return;
    }
    switch (rno1) {
    case R1_ARMOR_HIDE:
        Hide();
        if ((parentPl->plFlag & PLFLG_ARMOR) && subKind < parentPl->armorNum)
            rno1++;
        break;
    case R1_ARMOR_START_INIT:
        rno1++;
        motion.setMotion(motionPtr, MOT_START + subKind, NULL, 0, sequencePtr, MOT_START + subKind, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effWait = 0;
        /* fall through */
    case R1_ARMOR_START:
        Show();
        if (armor_end_ck() == 1)
            return;
        if (motion.moveMotion() == _Motion::STATE_END)
            rno1++;
        eff_call_ck();
        break;
    case R1_ARMOR_LOOP_INIT:
        rno1++;
        motion.setMotion(motionPtr, MOT_LOOP + subKind, NULL, 0, sequencePtr, MOT_LOOP + subKind, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        /* fall through */
    case R1_ARMOR_LOOP:
        Show();
        if (armor_end_ck() == 1)
            return;
        motion.moveMotion();
        eff_call_ck();
        break;
    }
    copyVec(pos, parentPl->getWMat2()[3]);
}

void cPlWep1107::attackPosScale(u32 no, VEC &attackPos, ATK_CK_WORK &work)
{
    if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_JUMP_L) {
        switch (no) {
        case 0:
            attackPos[2] = 17.0f;
            work.range = 4.0f;
            break;
        case 1:
            attackPos[2] = 27.0f;
            work.range = 2.0f;
            break;
        }
    }
}

/* Hides this piece and returns 1 when a hit has broken it, the special attack starts again or the player is defeated. */
int cPlWep1107::armor_end_ck()
{
    if (!(parentPl->plFlag & PLFLG_ARMOR) || (parentPl->emflg & EMFLG_DIE_EVENT) ||
        subKind >= parentPl->armorNum) {
        rno1 = R1_ARMOR_HIDE;
        Hide();
        if (parentPl->nowDamage)
            effect_sys.emi_set(EFF_ARMOR_BREAK, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        return 1;
    }
    return 0;
}

void cPlWep1107::eff_call_ck()
{
    effWait %= 3;
    if (effWait == 0)
        effect_sys.emi_set(EFF_ARMOR, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    effWait++;
}
