/* Three kinds of soldiers with a task of their own: EM_TYPE_HORN calls reinforcements with a horn or is a messenger, EM_TYPE_BOMB
   runs at its target with a bomb or stuns it with poison, EM_TYPE_NIGE runs away. Every soldier on foot is a cEm17; the other
   types use the code of cEm20 and the classes behind it. */
#include "cEm17.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmWep.h"
#include "cGame.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "libc.h"
#include "sub.h"
#include "sub_draw.h"

enum
{
    BOMB_TIME = 500
};

enum /* rno2 of em22_r1_move_atk_2() */
{
    RNO2_VANISH = 2 /* vanishes; without spreading poison if it starts here */
};

#define TARGET_FAR 9999999.0f

/* The effects */
enum
{
    EFF_BAKUHATU = 0xA9,
    EFF_FUSE_START = 0xBB,
    EFF_FUSE = 0xBC,
    EFF_HORN = 0xFC,
    EFF_DOKU_HAND = 0x260,
    EFF_DOKU = 0x261
};

/* The sounds */
enum
{
    SE_FUSE = 0x15,
    SE_FUSE_START = 0x16,
    SE_HORN = 0x3B, /* of cRoom::stageBankNo */
    SE_BAKUHATU = 0xD2,
    SE_VANISH = 0xDE
};

/* The motions */
enum
{
    MOT_DOKU = 0x99
};

/* An event in the sequence of a motion */
enum
{
    SEQ_ATK_SE = 0x1800
};

void cEm17::Initialize()
{
    switch (emType) {
    case EM_TYPE_HORN:
    case EM_TYPE_BOMB:
    case EM_TYPE_NIGE:
        scale = 1.0f;
        em_base_initialize();
        setRno0123(R0_INIT, 0, 0, 0);
        oba.Oba_init_mat(this, 4.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
        break;
    default:
        cEm20::Initialize();
        break;
    }
}

void cEm17::r0_init()
{
    switch (emType) {
    case EM_TYPE_HORN:
        em17_r0_init();
        break;
    case EM_TYPE_BOMB:
        em22_r0_init();
        break;
    case EM_TYPE_NIGE:
        em23_r0_init();
        break;
    default:
        cEm20::r0_init();
        break;
    }
}

void cEm17::Search_Target()
{
    switch (emType) {
    case EM_TYPE_HORN:
    case EM_TYPE_NIGE:
        cEm20::Search_Target();
        break;
    case EM_TYPE_BOMB:
        em22_Search_Target();
        break;
    default:
        cEm20::Search_Target();
        break;
    }
}

void cEm17::r0_move()
{
    switch (emType) {
    case EM_TYPE_HORN:
        em17_r0_move();
        break;
    case EM_TYPE_BOMB:
        em22_r0_move();
        break;
    case EM_TYPE_NIGE:
        em23_r0_move();
        break;
    default:
        cEm20::r0_move();
        break;
    }
}

void cEm17::sub_main()
{
    switch (emType) {
    case EM_TYPE_HORN:
        em17_sub_main();
        break;
    case EM_TYPE_BOMB:
        em22_sub_main();
        break;
    case EM_TYPE_NIGE:
        break;
    default:
        cEm20::sub_main();
        break;
    }
}

void cEm17::em17_r0_init()
{
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    if (wep00Ptr) {
        wep00Ptr->attachParent(this, PARTS_HAND_L);
        wep00Ptr->setOyaPtr(this);
    }
    if (wep01Ptr) {
        wep01Ptr->attachParent(this, PARTS_ROOT);
        ((cEmWep *)wep01Ptr)->setOyaPtr(this);
    }
    setRno01(R0_MOVE, R1_WAIT00);
    hornTime = 0;
    if (variant == VARIANT_DENREI) {
        if (wep00Ptr)
            wep00Ptr->Hide();
        oba.flag |= cOba::OBA_OFF;
    }
    em_base_wep_init();
}

void cEm17::em23_r0_init()
{
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    if (wep00Ptr) {
        wep00Ptr->attachParent(this, PARTS_BODY);
        wep00Ptr->setOyaPtr(this);
    }
    em_base_wep_init();
    setRno01(R0_MOVE, R1_WAIT00);
}

void cEm17::em17_r0_move()
{
    em_kage_set();
    switch (rno1) {
    default:
        setRno01(R0_MOVE, R1_WAIT00);
        /* fall through */
    case R1_WAIT00:
    case R1_WAIT01:
    case R1_ATK_DASH:
        em17_r1_move_wait();
        break;
    case R1_MOVE:
        if (variant == VARIANT_HORN)
            em17_r1_move_move();
        else
            em17_r1_move_Denrei_move();
        break;
    case R1_MOVE2:
        em17_r1_move_go_home();
        break;
    case R1_B_ATK01:
    case R1_B_ATK02:
    case R1_B_ATK03:
    case R1_B_ATK04:
    case R1_S_ATK01:
    case R1_S_ATK02:
    case R1_S_ATK03:
    case R1_S_ATK04:
        em17_r1_move_atk();
        break;
    }
}

void cEm17::em23_r0_move()
{
    em_kage_set();
    switch (rno1) {
    default:
        setRno01(R0_MOVE, R1_WAIT00);
        /* fall through */
    case R1_WAIT00:
    case R1_WAIT01:
        em23_r1_move_wait();
        break;
    case R1_MOVE:
        em23_r1_move_move();
        break;
    case R1_MOVE2:
        em23_r1_move_go_home();
        break;
    }
}

/* Stands and turns to the target. The soldier with the horn blows it when the player is near and runs away when he
   comes closer; the messenger walks on. */
void cEm17::em17_r1_move_wait()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f, MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 5.0f);
        if (motion.moveMotion()) {
            if (timer < 10)
                timer++;
            if (!(emBaseFlg & EMBASEFLG_STAY)) {
                if (variant == VARIANT_HORN) {
                    if (targetDist < searchDist) {
                        if ((emBaseFlg & EMBASEFLG_TARGET_PL) && GameRnd() % 10 < 8)
                            setRno01(R0_MOVE, R1_B_ATK01);
                        if (targetDist < emExt->fleeDist && timer >= 2)
                            setRno01(R0_MOVE, R1_MOVE);
                    }
                } else {
                    setRno01(R0_MOVE, R1_MOVE);
                }
            } else if (targetDist >= 10.0f) {
                setRno01(R0_MOVE, R1_MOVE2);
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        setKyoukouRtn();
        break;
    }
}

/* Runs away. */
void cEm17::em17_r1_move_move()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        timer = 0;
        if ((emBaseFlg & EMBASEFLG_GENE) && targetDist > searchDist)
            setMotionSpeed(this, 3.0f);
        else
            setMotionSpeed(this, 1.0f);
        rno2++;
        nigeAng = Muki_plus_y(pos, targetPos, ang[1], PI);
        nigeAng = Adjust_theta(nigeAng + PI);
        /* fall through */
    case 1: /* runs for 120 frames, away from walls */
        if (get_motStopTimer())
            break;
        ang[1] = Rot_theta_AB(nigeAng, ang[1], PI / 6.0f);
        motion.moveMotion();
        timer++;
        if (timer % 10 == 0) {
            MTX rot;
            VEC to = {0.0f, 0.0f, 0.0f, 1.0f};
            f32 wallAng;

            to[2] = 20.0f;
            sceVu0UnitMatrix(rot);
            sceVu0RotMatrixY(rot, rot, ang[1]);
            sceVu0ApplyMatrix(to, rot[0], to);
            capVu0AddVectorXYZ(to, pos, to);
            if (atari_Check(pos, to, wallAng))
                nigeAng = wallAng;
        }
        if (timer > 120)
            setRno01(R0_MOVE, R1_WAIT00);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        setKyoukouRtn();
        break;
    }
}

/* Blows the horn. */
void cEm17::em17_r1_move_atk()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_b_atk_1(), NULL, 0, sequencePtr, mot_no_ret_b_atk_1(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_WAIT00);
        if (motion.motion[MOTION_HALF_0].seqFlag & SEQ_ATK_SE) {
            hornCnt = 0;
            hornTime = 150;
            SndSE.seReq3D(Game.get_pRoom()->stageBankNo, SE_HORN, pos, 0, 0, 0, 0);
        }
        if (hornTime) {
            if (((hornCnt >= 0 && hornCnt <= 70) || (hornCnt >= 110 && hornCnt <= 190)) && hornCnt % 5 == 0) {
                if (wep00Ptr)
                    effect_sys.emi_set(EFF_HORN, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
            hornCnt++;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Returns to the position that it guards. */
void cEm17::em17_r1_move_go_home()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        f32 homeAng = Muki_plus_y(pos, movePos, ang[1], PI);
        ang[1] = Rot_theta_AB(homeAng, ang[1], PI / 6.0f);
        motion.moveMotion();
        if (!(emBaseFlg & EMBASEFLG_STAY) || targetDist < 10.0f)
            setRno01(R0_MOVE, R1_WAIT00);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm17::em17_sub_main()
{
    if (hornTime) {
        if (hornTime % 15 == 0)
            pEmGroupInfo->enemyRndSet(-1);
        hornTime--;
    }
}

/* The messenger follows his route. */
void cEm17::em17_r1_move_Denrei_move()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 180.0f * 10.0f);
        motion.moveMotion();
        if (emBaseFlg & EMBASEFLG_STAY)
            setRno01(R0_MOVE, R1_WAIT00);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Stands and turns to the target until it comes near. */
void cEm17::em23_r1_move_wait()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f, MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        if (targetOn)
            ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 5.0f);
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        timer++;
        if (timer % 10 == 0) {
            if (!(emBaseFlg & EMBASEFLG_STAY) && !(emBaseFlg & EMBASEFLG_EVENT_ROOT)) {
                if (targetDist < searchDist && targetDist < emExt->fleeDist && timer > 180)
                    setRno01(R0_MOVE, R1_MOVE);
            } else if (targetDist >= 10.0f) {
                setRno01(R0_MOVE, R1_MOVE2);
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Runs away; some of them scream. */
void cEm17::em23_r1_move_move()
{
    int rate;

    switch (rno2) {
    case 0: /* begins to run; one in five screams, or one in two of those with a name */
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        timer = 0;
        if ((emBaseFlg & EMBASEFLG_GENE) && targetDist > searchDist)
            setMotionSpeed(this, 3.0f);
        else
            setMotionSpeed(this, 1.0f);
        rate = 5;
        if (nameId != -1)
            rate = 2;
        if (GameRnd() % rate == 0)
            SndSE.seReq3D(voiceBank(), GameRnd() % 5 + VOICE_NIGE, pos, 0, 0, 0, 0);
        rno2++;
        nigeAng = Muki_plus_y(pos, targetPos, ang[1], PI);
        nigeAng = Adjust_theta(nigeAng + PI);
        /* fall through */
    case 1: /* runs for 180 frames, away from walls */
        ang[1] = Rot_theta_AB(nigeAng, ang[1], PI / 12.0f);
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        timer++;
        if (timer % 10 == 0) {
            MTX rot;
            VEC to = {0.0f, 0.0f, 0.0f, 1.0f};
            f32 wallAng;

            to[2] = 20.0f;
            sceVu0UnitMatrix(rot);
            sceVu0RotMatrixY(rot, rot, ang[1]);
            sceVu0ApplyMatrix(to, rot[0], to);
            capVu0AddVectorXYZ(to, pos, to);
            if (atari_Check(pos, to, wallAng))
                nigeAng = wallAng;
        }
        if (timer > 180)
            setRno01(R0_MOVE, R1_WAIT00);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Returns to the position that it guards. */
void cEm17::em23_r1_move_go_home()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        f32 homeAng = Muki_plus_y(pos, movePos, ang[1], PI);
        ang[1] = Rot_theta_AB(homeAng, ang[1], PI / 6.0f);
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (!(emBaseFlg & EMBASEFLG_STAY) || targetDist < 10.0f)
            setRno01(R0_MOVE, R1_WAIT00);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm17::em22_r0_init()
{
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    if (wep00Ptr) {
        wep00Ptr->attachParent(this, PARTS_BODY);
        wep00Ptr->setOyaPtr(this);
    }
    setRno01(R0_MOVE, R1_WAIT00);
    blink = 0;
    isRun = 0;
    bombFall = 0;
    bombState = BOMB_OFF;
    fuseCnt = 0;
    turnRate = 1.0f;
    if (variant == VARIANT_BOMB_DOKU_STAND) {
        bombKind = BOMB_DOKU_STAND;
    } else if (variant == VARIANT_BOMB_DOKU_PL) {
        bombKind = BOMB_DOKU_PL;
    } else if (variant == VARIANT_BOMB_DOKU) {
        if (Game.GetRealDifficulty() == DIFFICULTY_HARD)
            bombKind = BOMB_DOKU_FAST;
        else
            bombKind = BOMB_DOKU;
        SetClutNo(3);
        if (wep00Ptr)
            wep00Ptr->Hide();
        dokuAng = 0.0f;
    } else {
        bombKind = BOMB_FIRE;
    }
    em_base_wep_init();
    kageOn = 1;
    targetPl = PlCtrl.pPl;
    emflg |= EMFLG_ALWAYS_MOVE;
}

/* A BOMB_DOKU_STAND has no target, a BOMB_DOKU_PL only looks for the player, the others for the nearest opponent. */
void cEm17::em22_Search_Target()
{
    f32 (*mat)[4];

    if (bombKind == BOMB_DOKU_STAND) {
        target = NULL;
        return;
    }
    if (Game.get_pRoom()->gameFrameCnt % ((uniqueId & 7) + 1) == 0) {
        emBaseFlg &= ~EMBASEFLG_TARGET_PL;
        if (bombKind == BOMB_DOKU_PL) {
            target = em22_getTarget_Pl(*this, targetDist);
            if (target) {
                targetOn = 1;
                emBaseFlg &= ~EMBASEFLG_STAY;
                emBaseFlg &= ~EMBASEFLG_EVENT_ROOT;
                mat = target->getPartsPtr(PARTS_ROOT)->getWMat2();
                u32 go;
                if (group->rootState == cEmGroupInfo::UNIT_WALK)
                    go = GO_EVENT_ROOT;
                else
                    go = GO_BASE;
                switch (go) {
                case GO_TARGET:
                    copyVec(targetPos, mat[3]);
                    SearchRoot(mat[3]);
                    targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
                    break;
                case GO_EVENT_ROOT:
                    Search_EventRoot();
                    copyVec(targetPos, mat[3]);
                    targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
                    emBaseFlg |= EMBASEFLG_EVENT_ROOT;
                    break;
                case GO_BASE:
                    emBaseFlg |= EMBASEFLG_STAY;
                    copyVec(targetPos, basePos);
                    SearchRoot(basePos);
                    targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
                    break;
                }
            } else {
                targetOn = 0;
            }
        } else {
            if (emflg & EMFLG_FRIEND)
                target = EmCtrl.EmSearchNear(*this, EMFLG_ENEMY, targetDist);
            else
                target = EmCtrl.EmSearchNear(*this, EMFLG_FRIEND, targetDist);
            if (target) {
                targetOn = 1;
                if (PlCtrl.pPl == target)
                    emBaseFlg |= EMBASEFLG_TARGET_PL;
                emBaseFlg &= ~EMBASEFLG_STAY;
                emBaseFlg &= ~EMBASEFLG_EVENT_ROOT;
                if (emBaseFlg & EMBASEFLG_TARGET_PL) {
                    mat = target->getPartsPtr(PARTS_ROOT)->getWMat2();
                    u32 go = GO_TARGET; /* it attacks him in both cases */
                    if (emSearchBlockCk(mat[3], moveArea) || (emBaseFlg & EMBASEFLG_GENE) || isRun == 1)
                        go = GO_TARGET;
                    switch (go) {
                    case GO_TARGET:
                        copyVec(targetPos, mat[3]);
                        SearchRoot(mat[3]);
                        targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
                        break;
                    case GO_EVENT_ROOT:
                        Search_EventRoot();
                        copyVec(targetPos, mat[3]);
                        targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
                        emBaseFlg |= EMBASEFLG_EVENT_ROOT;
                        break;
                    case GO_BASE:
                        emBaseFlg |= EMBASEFLG_STAY;
                        copyVec(targetPos, basePos);
                        SearchRoot(basePos);
                        targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
                        break;
                    }
                }
            } else {
                targetOn = 0;
            }
        }
    } else {
        target = NULL;
    }
    if (PlCtrl.pPl->hp == -1) {
        emBaseFlg |= EMBASEFLG_STAY;
        emBaseFlg &= ~EMBASEFLG_ROOT;
        copyVec(targetPos, pos);
        targetDist = get_Vu0LengthAB(targetPos, pos);
    }
}

/* Returns the player if em can reach him, otherwise NULL. */
cPl *cEm17::em22_getTarget_Pl(cEnemyHuman &em, f32 &dist)
{
    f32 length = TARGET_FAR;

    if (&em != PlCtrl.pPl && em.emSearchBlockCk(PlCtrl.pPl->getWorldPos(), em.moveArea) && PlCtrl.pPl->hp >= 0
        && !(PlCtrl.pPl->paramSkillFlg & PARAM_SKILL_NO_TARGET))
        length = capVu0LengthAB(PlCtrl.pPl->getOldWorldPos(), em.getOldWorldPos());
    if (length != TARGET_FAR)
        return PlCtrl.pPl;
    return NULL;
}

/* The bomb: when the player is near or its time is up, the soldier stops to set it off. One with poison jumps back
   from the player and spreads it, or vanishes when its time is up. */
void cEm17::em22_sub_main()
{
    if (bombKind == BOMB_DOKU_STAND && rno0 == R0_MOVE && rno1 != R1_WAIT00)
        setRno01(R0_MOVE, R1_WAIT00);
    if (bombState == BOMB_GO) {
        if (bombKind == BOMB_FIRE)
            em22_set_Explosion();
        else
            em22_set_Dokugiri();
    }
    int isNear = 0;
    if (bombState == BOMB_BURN) {
        if (dmWait == 0) {
            if (em22_Check_Player())
                isNear = 1;
        }
        if (rno0 == R0_DAMAGE)
            dmWait = 60;
        if (isNear == 1 || bombTime == 0) {
            if (dmWait == 0) {
                if (bombKind == BOMB_FIRE) {
                    if (emBaseFlgDm) {
                        bombState = BOMB_GO;
                    } else if (rno1 != R1_B_ATK01) {
                        setRno01(R0_MOVE, R1_B_ATK01);
                        bombCnt = 0;
                    }
                } else if (rno1 != R1_B_ATK01 && rno1 != R1_WAIT01 && rno1 != R1_JUMP_UP && rno1 != R1_JUMP_TOP
                           && rno1 != R1_JUMP_DOWN && rno1 != R1_JUMP_GROUND) {
                    if (isNear == 1)
                        setRno01(R0_MOVE, R1_WAIT01);
                    else
                        setRno0123(R0_MOVE, R1_B_ATK01, RNO2_VANISH, 0);
                }
            }
        }
        if (bombTime != 0)
            bombTime--;
    }
    if (bombKind == BOMB_FIRE) {
        if (bombState) {
            em22_set_Blink();
            fuseCnt %= 180;
            if (fuseCnt == 0)
                SndSE.seReq3D(voiceBank(), SE_FUSE_START, pos, 0, 0, 0, 0);
            if (fuseCnt % 6 == 0) {
                if (!(emBaseFlg & EMBASEFLG_CLIP)) {
                    cEmWep *wep = wep00Ptr;
                    if (wep)
                        effect_sys.emi_set(EFF_FUSE, NULL, NULL, partsMat(wep->getPartsPtr(2)), wep, 0,
                                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
                SndSE.seReq3D(voiceBank(), SE_FUSE, pos, 0, 0, 0, 0);
            }
            fuseCnt++;
        }
        if ((emBaseFlgDm & DMFLG_LIE) && !(emflg & EMFLG_DIE_EVENT))
            bombState = BOMB_GO;
        if (emflg & EMFLG_DIE_EVENT) {
            if (blink == 1) {
                blink = 0;
                SetClutNo(0);
            }
        }
    }
}

/* The states of one with a bomb or poison. R1_WAIT01 is the pause before it jumps back. */
void cEm17::em22_r0_move()
{
    if (kageOn == 1)
        em_kage_set();
    switch (rno1) {
    default:
        setRno01(R0_MOVE, R1_WAIT00);
        /* fall through */
    case R1_WAIT00:
        em22_r1_move_wait();
        break;
    case R1_WAIT01:
        em22_r1_move_atk_wait();
        break;
    case R1_MOVE:
        em22_r1_move_move();
        break;
    case R1_MOVE2:
        em22_r1_move_move2();
        break;
    case R1_B_ATK01:
    case R1_B_ATK02:
    case R1_B_ATK03:
    case R1_B_ATK04:
    case R1_S_ATK01:
    case R1_S_ATK02:
    case R1_S_ATK03:
    case R1_S_ATK04:
        if (bombKind == BOMB_FIRE)
            em22_r1_move_atk();
        else
            em22_r1_move_atk_2();
        break;
    case R1_JUMP_UP:
        em_r1_move_jump_up();
        break;
    case R1_JUMP_TOP:
        em_r1_move_jump_top();
        break;
    case R1_JUMP_DOWN:
        em_r1_move_jump_down();
        break;
    case R1_JUMP_GROUND:
        em_r1_move_jump_ground();
        break;
    }
}

/* Stands and turns to the target; when the player is near, it runs at him. A BOMB_DOKU_PL walks to him, a BOMB_DOKU_STAND
   only stands. */
void cEm17::em22_r1_move_wait()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f, MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (dmWait)
            dmWait--;
        motion.moveMotion();
        if (bombKind != BOMB_DOKU_STAND) {
            if (targetOn)
                ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 5.0f);
            timer++;
            if (bombKind == BOMB_DOKU_PL) {
                if (!(emBaseFlg & EMBASEFLG_STAY)) {
                    if (capVu0LengthAB(getWorldPos(), targetPl->getWorldPos()) < 100.0f)
                        setRno01(R0_MOVE, R1_MOVE);
                }
            } else if (bombKind == BOMB_FIRE || dmWait == 0) {
                if (timer % 10 == 0) {
                    if (!(*getEmBaseFlg() & EMBASEFLG_STAY) && (*getEmBaseFlg() & EMBASEFLG_TARGET_PL)
                        && targetDist < searchDist)
                        setRno01(R0_MOVE, R1_MOVE2);
                }
                if (bombKind != BOMB_FIRE) {
                    if (bombState == BOMB_GO) {
                        setRno01(R0_MOVE, R1_B_ATK01);
                        rno2 = RNO2_VANISH;
                    }
                }
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Walks to the target; a BOMB_DOKU_PL walks slowly. */
void cEm17::em22_r1_move_move()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        if (bombKind == BOMB_DOKU_PL)
            setMotionSpeed(this, 0.5f);
        rno2++;
        /* fall through */
    case 1:
        if (bombKind != BOMB_DOKU_PL) {
            if ((emBaseFlg & EMBASEFLG_GENE) && targetDist > searchDist)
                setMotionSpeed(this, 3.0f);
            else
                setMotionSpeed(this, 1.0f);
        }
        if (get_motStopTimer())
            break;
        if (bombKind == BOMB_DOKU_PL && wallTurnWait != 0)
            ang[1] = Muki_plus_y(pos, PlCtrl.pPl->getWorldPos(), ang[1], PI / 180.0f * 10.0f);
        else
            ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 180.0f * 10.0f);
        motion.moveMotion();
        if (bombKind == BOMB_DOKU_PL) {
            if (capVu0LengthAB(getWorldPos(), targetPl->getWorldPos()) > 200.0f) {
                setRno01(R0_MOVE, R1_WAIT00);
                emBaseFlg &= ~EMBASEFLG_GENE;
            }
        } else {
            if (targetDist < searchDist) {
                setRno01(R0_MOVE, R1_WAIT00);
                emBaseFlg &= ~EMBASEFLG_GENE;
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Runs at the target with the fuse burning. */
void cEm17::em22_r1_move_move2()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* begins to run; the fuse starts to burn */
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        if (bombState == BOMB_OFF) {
            bombTime = BOMB_TIME;
            bombState = BOMB_BURN;
            if (bombKind == BOMB_FIRE) {
                cEmWep *wep = wep00Ptr;
                if (wep)
                    effect_sys.emi_set(EFF_FUSE_START, NULL, NULL, partsMat(wep->getPartsPtr(2)), wep, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
        }
        setMotionSpeed(this, 1.0f);
        isRun = 1;
        if (emBaseFlg & EMBASEFLG_GENE) {
            if (targetDist > searchDist)
                setMotionSpeed(this, 3.0f);
            else
                setMotionSpeed(this, 1.0f);
        } else {
            setMotionSpeed(this, 1.0f);
        }
        rno2++;
        /* fall through */
    case 1: /* runs, faster the less time is left; at a wall it drops its bomb, or vanishes with its poison */
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, movePos, ang[1], turnRate * (PI / 180.0f));
        if (dmWait)
            dmWait--;
        switch (bombTime) {
        case 100:
            setMotionSpeed(this, 2.0f);
            turnRate = 2.0f;
            break;
        case 300:
            setMotionSpeed(this, 1.5f);
            turnRate = 1.5f;
            break;
        }
        motion.moveMotion();
        if (em22_Check_Kabe()) {
            setRno01(R0_MOVE, R1_B_ATK01);
            if (bombKind != BOMB_FIRE)
                rno2 = RNO2_VANISH;
            bombCnt = 0;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* The soldier and his bomb flash in another colour, faster and faster. */
void cEm17::em22_set_Blink()
{
    u32 cnt = Game.get_pRoom()->gameFrameCnt;

    if (cnt % ((bombTime / 200 + 1) * 10) < 5) {
        if (blink == 0) {
            blink = 1;
            SetClutNo(1);
        }
    } else {
        if (blink == 1) {
            blink = 0;
            SetClutNo(0);
        }
    }
}

/* Returns whether the player is near. */
int cEm17::em22_Check_Player()
{
    f32 dist = capVu0LengthAB(pos, PlCtrl.pPl->pos);
    f32 range;

    if (bombKind == BOMB_FIRE)
        range = 15.0f;
    else
        range = 20.0f;
    if (dist < range)
        return 1;
    return 0;
}

/* Returns whether there is a wall in front of it. */
int cEm17::em22_Check_Kabe()
{
    if (bombTime % 5)
        return 0;

    MTX rot;
    VEC to = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC from;

    to[2] = 20.0f;
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixY(rot, rot, ang[1]);
    sceVu0ApplyMatrix(to, rot[0], to);
    capVu0AddVectorXYZ(to, pos, to);
    copyVec(from, pos);
    to[1] += 15.0f;
    from[1] += 15.0f;
    return cAD.HitCheck(from, to, ATARI_WALL, 0);
}

/* Stops, vanishes and leaves its bomb behind. */
void cEm17::em22_r1_move_atk()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* stops */
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: /* vanishes after 20 frames and drops its bomb, which explodes 16 frames later */
        bombCnt++;
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (bombCnt == 20) {
            effect_sys.emi_set(EFF_COM_WARP, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_VANISH, pos, 0, 0, 0, 0);
            emflg |= EMFLG_NO_HIT;
            dmCnt = 600;
            Hide();
            lifeBarType = LIFE_BAR_NONE;
            if (emflg & EMFLG_KAGE) {
                emflg &= ~EMFLG_KAGE;
                effect_sys.eff_del(EFF_COM_KAGE, cEFF_SYSTEM::EFF_KIND_2, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
                kageOn = 0;
            }
            if (wep00Ptr) {
                wep00Ptr->detachParent();
                copyVec(getWep00Ptr()->pos, getPartsPtr(PARTS_BODY)->getWMat2()[3]);
            }
            f32 x = getPartsPtr(PARTS_BODY)->getWMat2()[2][0];
            f32 y = getPartsPtr(PARTS_BODY)->getWMat2()[2][1];
            f32 z = getPartsPtr(PARTS_BODY)->getWMat2()[2][2];
            if (wep00Ptr) {
                getWep00Ptr()->ang[0] = -atan2f(y, sqrtf(x * x + z * z));
                getWep00Ptr()->ang[1] = atan2f(x, z);
                if (getWep00Ptr()->ang[0] > PI / 2.0f)
                    getWep00Ptr()->ang[0] = PI - getWep00Ptr()->ang[0];
                else if (getWep00Ptr()->ang[0] < -PI / 2.0f)
                    getWep00Ptr()->ang[0] = -PI - getWep00Ptr()->ang[0];
            }
            bombFall = 1;
        }
        if (bombCnt >= 36) {
            bombState = BOMB_GO;
            rno2++;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* The bomb explodes, and the soldier is gone. */
void cEm17::em22_set_Explosion()
{
    ATK_CK_WORK work;

    work.power = emExt->atkPower;
    work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    work.flag = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08;
    work.range = 30.0f;
    work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
    work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    work.se = ATK_CK_WORK::ATK_SE_WEP010;
    work.basaraUpTime = 0;
    work.no = 0;
    Attack_ck(*this, pos, pos, work);
    VEC effPos;
    copyVec(effPos, getPartsPtr(PARTS_ROOT)->getWMat2()[3]);
    effect_sys.emi_set(EFF_BAKUHATU, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_BAKUHATU, pos, 0, 0, 0, 0);
    emflg |= EMFLG_DIE;
    emBaseFlg |= EMBASEFLG_DIE_SOON;
}

/* Spreads its poison, turning meanwhile, and vanishes. */
void cEm17::em22_r1_move_atk_2()
{
    switch (rno2) {
    case 0: /* bends down, then holds both hands in front of its face */
        motion.setMotion(motionPtr, MOT_DOKU, NULL, 0, sequencePtr, MOT_DOKU, 0.0f, 30.0f, MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* spreads the poison from SEQ_ATK_SE on, until the motion ends */
        bombCnt++;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            dokuTime = 120;
            rno2++;
        }
        if (motion.motion[MOTION_HALF_0].seqFlag & SEQ_ATK_SE) {
            VEC ofs;
            MTX rot;

            ofs[0] = 0.0f;
            ofs[1] = 0.0f;
            ofs[2] = 20.0f;
            ofs[3] = 1.0f;
            sceVu0UnitMatrix(rot);
            sceVu0RotMatrixY(rot, rot, ang[1]);
            capVu0ApplyMatrixXYZ(ofs, rot, ofs);
            capVu0AddVectorXYZ(dokuPos, pos, ofs);
            bombState = BOMB_GO;
            dokuRange = 2.0f;
        }
        if (bombState == BOMB_GO) {
            dokuTime = 12;
            dokuAng += 0.01f;
            if (dokuAng < PI / 180.0f * 63.0f)
                ang[1] += 0.01f;
            else
                ang[1] -= 0.01f;
        }
        if ((timer >= 50 && timer <= 130) || (timer >= 157 && timer <= 267)) {
            if (timer % 2 == 0)
                effect_sys.emi_set(EFF_DOKU_HAND, NULL, NULL, partsMat(getPartsPtr(PARTS_HAND_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        timer++;
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case RNO2_VANISH:
        effect_sys.emi_set(EFF_COM_WARP, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_VANISH, pos, 0, 0, 0, 0);
        emflg |= EMFLG_NO_HIT;
        dmCnt = 1300;
        Hide();
        if (wep00Ptr)
            wep00Ptr->Hide();
        lifeBarType = LIFE_BAR_NONE;
        if (emflg & EMFLG_KAGE) {
            emflg &= ~EMFLG_KAGE;
            effect_sys.eff_del(EFF_COM_KAGE, cEFF_SYSTEM::EFF_KIND_2, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
            kageOn = 0;
        }
        timer = 120;
        rno2++;
        /* fall through */
    case 3: /* invisible; after 120 frames it is taken away */
        if (timer == 0) {
            emflg |= EMFLG_DIE;
            emBaseFlg |= EMBASEFLG_DIE_SOON;
        } else {
            timer--;
        }
        break;
    }
}

/* The cloud of poison grows; it stuns, but does no damage. */
void cEm17::em22_set_Dokugiri()
{
    if (dokuTime == 0)
        return;
    dokuTime--;
    if ((Game.get_pRoom()->gameFrameCnt & 3) == 0) {
        effect_sys.emi_set(EFF_DOKU, dokuPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        ATK_CK_WORK work;
        work.power = 0.0f;
        work.kind = ATK_CK_WORK::ATK_KIND_SIBIRE;
        work.flag = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_PIYO | ATK_CK_WORK::ATK_FLAG_08;
        work.range = dokuRange;
        work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
        work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
        work.se = ATK_CK_WORK::ATK_SE_NONE;
        work.basaraUpTime = 0;
        work.no = 0;
        Attack_ck(*this, dokuPos, dokuPos, work);
        if (dokuRange < 20.0f)
            dokuRange += 1.0f;
        else
            dokuRange = 20.0f;
    }
}

/* Waits a moment and jumps back. */
void cEm17::em22_r1_move_atk_wait()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f, MOT_FLG_DEFAULT);
        if (bombKind == BOMB_DOKU_FAST)
            timer = 0;
        else
            timer = 30;
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 5.0f);
        if (timer == 0) {
            VEC to;
            MTX rot;

            to[0] = 0.0f;
            to[1] = 0.0f;
            to[2] = -20.0f;
            to[3] = 1.0f;
            sceVu0UnitMatrix(rot);
            sceVu0RotMatrixY(rot, rot, ang[1]);
            capVu0ApplyMatrixXYZ(to, rot, to);
            capVu0AddVectorXYZ(to, pos, to);
            set_moveXZ_jumping(pos, to);
            setRno01(R0_MOVE, R1_JUMP_UP);
        } else {
            timer--;
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}
