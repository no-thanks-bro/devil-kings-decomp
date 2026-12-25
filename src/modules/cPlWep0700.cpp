/* The bow of cPl07, and the arrow that one cutscene shows (subKind 1). */
#include "cObj.h"
#include "cPlWep0700.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"

enum
{
    EVT_FILE_WEP = 0x78E /* cPl::plEventFileCode: the cutscene that shows the arrow, with cPl07 as an enemy */
};

enum
{
    EFF_ZANZOU = 0x6B
};

cPlWep0700::cPlWep0700()
{
}

cPlWep0700::~cPlWep0700()
{
}

void cPlWep0700::Initialize()
{
    int no = 0;

    commonInitialize();
    if (subKind)
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    else
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
    attackNum = 3;
    keep_AttackTbl(3);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, no++, 0, 3.0f, -5.0f, 0.0f, 0.0f);
    setAttackTbl(this, no++, 0, 3.0f, 5.0f, 0.0f, 0.0f);
    setAttackTbl(this, no++, 0, 4.0f, 0.0f, 0.0f, 6.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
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

void cPlWep0700::Release()
{
    commonRelease();
}

void cPlWep0700::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0700::r0_move()
{
    switch (subKind) {
    case 0:
        r0_move0();
        break;
    case 1:
        r0_move1();
        break;
    }
}

/* The bow: plays the motion with the number of the player's motion. */
void cPlWep0700::r0_move0()
{
    if (wepFlag & WEP_FLAG_RESET_MOVE)
        rno1 = 0;
    switch (rno1) {
    case 0:
        motion.setMotion(motionPtr, parentPl->motion.motion[MOTION_HALF_0].motionNo, NULL, 0, sequencePtr,
                         parentPl->motion.motion[MOTION_HALF_0].motionNo, 0.0f, 0.0f,
                         parentPl->motion.motion[MOTION_HALF_0].flag);
        rno1 = 1;
        /* fall through */
    case 1:
        motion.moveMotion();
        break;
    }
}

/* The arrow, shown only in the cutscene EVT_FILE_WEP. */
void cPlWep0700::r0_move1()
{
    switch (rno1) {
    case 0: /* hidden until the cutscene starts */
        Hide();
        if (parentPl->rno1 != PL_RNO1_EVENT || parentPl->get_plEventFileCode() != EVT_FILE_WEP)
            break;
        rno1++;
        /* fall through */
    case 1:
        rno1++;
        motion.setMotion(motionPtr, parentPl->motion.motion[MOTION_HALF_0].motionNo, NULL, 0, sequencePtr,
                         parentPl->motion.motion[MOTION_HALF_0].motionNo, 0.0f, 0.0f,
                         parentPl->motion.motion[MOTION_HALF_0].flag);
        /* fall through */
    case 2: /* until the cutscene ends */
        Show();
        if (parentPl->rno1 != PL_RNO1_EVENT) {
            rno1 = 0;
            Hide();
        }
        break;
    }
}

void cPlWep0700::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        switch (no) {
        case 0:
            pos[2] = 6.0f;
            work.range = 6.0f;
            break;
        case 1:
            pos[2] = 6.0f;
            work.range = 6.0f;
            break;
        case 2:
            pos[2] = 12.0f;
            work.range = 7.0f;
            break;
        }
        break;
    }
}
