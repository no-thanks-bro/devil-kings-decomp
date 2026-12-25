/* The large soldiers: EM_TYPE_IWA throws rocks, EM_TYPE_HAMMER slams a hammer on the ground and makes it shake, EM_TYPE_TOSSHIN
   charges at his target while spinning, and EM_TYPE_FIRE sets fire to a gate. */
#include "cEm20.h"
#include "caplib.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmWep.h"
#include "cGame.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "sub.h"
#include "sub_draw.h"

/* The effects */
enum
{
    EFF_ATK_START = 0x4,
    EFF_FIRE = 0x128,        /* in front of its weapon, with SE_FIRE */
    EFF_HAMMER = 0x129
};

/* The sounds */
enum
{
    SE_FIRE = 0x28, /* of cRoom::stageBankNo */
    SE_HAMMER_START = 0xD6,
    SE_HAMMER = 0xD7,
    SE_TOSSHIN = 0xD9
};

/* The motions */
enum
{
    MOT_IWA_ATK_WAIT = 0xA8,
    MOT_TOSSHIN_START = 0xC6,
    MOT_TOSSHIN_LOOP = 0xC7,
    MOT_TOSSHIN_END = 0xC8
};

/* The events in the sequence of a motion, only for these enemies */
enum
{
    SEQ_HAMMER = 0x1000000, /* the hammer hits the ground */
    SEQ_IWA = 0x1000000,
    SEQ_IWA_DUST_ON = 0x2000000,
    SEQ_IWA_DUST_OFF = 0x4000000
};

void cEm20::Initialize()
{
    switch (emType) {
    case EM_TYPE_IWA:
        Initialize_em18();
        break;
    case EM_TYPE_HAMMER:
        Initialize_em19();
        break;
    case EM_TYPE_TOSSHIN:
        Initialize_em20();
        break;
    case EM_TYPE_FIRE:
        Initialize_em21();
        break;
    default:
        cEm02::Initialize();
        break;
    }
}

void cEm20::r0_init()
{
    switch (emType) {
    case EM_TYPE_IWA:
        r0_init_em18();
        break;
    case EM_TYPE_HAMMER:
        r0_init_em19();
        break;
    case EM_TYPE_TOSSHIN:
        r0_init_em20();
        break;
    case EM_TYPE_FIRE:
        r0_init_em21();
        break;
    default:
        cEm02::r0_init();
        break;
    }
}

void cEm20::em_r1_move_wait00()
{
    switch (emType) {
    case EM_TYPE_IWA:
        Em18_r1_move_wait_em18();
        break;
    case EM_TYPE_HAMMER:
        cEmBase::em_r1_move_wait00();
        break;
    case EM_TYPE_TOSSHIN:
        em_r1_move_wait00_em20();
        break;
    case EM_TYPE_FIRE:
        em_r1_move_wait00_em21();
        break;
    default:
        cEm02::em_r1_move_wait00();
        break;
    }
}

void cEm20::em_r1_move_move()
{
    switch (emType) {
    case EM_TYPE_IWA:
        Em18_r1_move_move_em18();
        break;
    case EM_TYPE_HAMMER:
        cEmBase::em_r1_move_move();
        break;
    case EM_TYPE_TOSSHIN:
        em_r1_move_move_em20();
        break;
    case EM_TYPE_FIRE:
        em_r1_move_move_em21();
        break;
    default:
        cEm02::em_r1_move_move();
        break;
    }
}

void cEm20::em_r1_move_s_atk01()
{
    switch (emType) {
    case EM_TYPE_IWA:
        Em18_r1_move_atk_wait_em18();
        break;
    case EM_TYPE_HAMMER:
        em_r1_move_s_atk01_em19();
        break;
    case EM_TYPE_TOSSHIN:
        em_r1_move_s_atk01_em20();
        break;
    case EM_TYPE_FIRE:
        em_r1_move_s_atk01_em21();
        break;
    default:
        cEm02::em_r1_move_s_atk01();
        break;
    }
}

void cEm20::em_r1_sub_battle_bk()
{
    switch (emType) {
    case EM_TYPE_IWA:
        break;
    case EM_TYPE_HAMMER:
        em_r1_sub_battle_bk_em19();
        break;
    case EM_TYPE_TOSSHIN:
        em_r1_sub_battle_bk_em20();
        break;
    case EM_TYPE_FIRE:
        em_r1_sub_battle_bk_em21();
        break;
    default:
        cEm02::em_r1_sub_battle_bk();
        break;
    }
}

void cEm20::em_r1_move_ukagai_l()
{
    switch (emType) {
    case EM_TYPE_IWA:
        break;
    case EM_TYPE_HAMMER:
        em_r1_move_ukagai_l_em19();
        break;
    case EM_TYPE_TOSSHIN:
        em_r1_move_ukagai_l_em20();
        break;
    case EM_TYPE_FIRE:
        break;
    default:
        cEm02::em_r1_move_ukagai_l();
        break;
    }
}

void cEm20::em_r1_move_ukagai_r()
{
    switch (emType) {
    case EM_TYPE_IWA:
        break;
    case EM_TYPE_HAMMER:
        em_r1_move_ukagai_r_em19();
        break;
    case EM_TYPE_TOSSHIN:
        em_r1_move_ukagai_r_em20();
        break;
    case EM_TYPE_FIRE:
        break;
    default:
        cEm02::em_r1_move_ukagai_r();
        break;
    }
}

void cEm20::sub_main()
{
    switch (emType) {
    case EM_TYPE_IWA:
    case EM_TYPE_HAMMER:
        break;
    case EM_TYPE_TOSSHIN:
        sub_main_em20();
        break;
    case EM_TYPE_FIRE:
        break;
    default:
        cEm02::sub_main();
        break;
    }
}

void cEm20::check_Seq_Original(u32 seqFlag, u32 group)
{
    switch (emType) {
    case EM_TYPE_IWA:
        check_Seq_Original_em18(seqFlag, group);
        break;
    }
}

void cEm20::em_Tobi_Shot()
{
    switch (emType) {
    case EM_TYPE_IWA:
        em_Tobi_Shot_em18();
        break;
    case EM_TYPE_HAMMER:
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
        break;
    default:
        cEm02::em_Tobi_Shot();
        break;
    }
}

void cEm20::Initialize_em20()
{
    scale = 1.0f;
    em_base_initialize();
    setRno0123(R0_INIT, 0, 0, 0);
    oba.Oba_init_mat(this, 4.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
}

void cEm20::r0_init_em20()
{
    restTime = 0;
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    if (wep00Ptr) {
        defMotFlg = 0;
        wep00Ptr->attachParent(this, PARTS_HAND_R);
        wep00Ptr->setOyaPtr(this);
    }
    em_base_wep_init();
    emBaseFlg |= EMBASEFLG_FIXED;
    turnStep = PI / 180.0f * 3.0f;
    emflg |= EMFLG_NO_PIYO;
    setRno01(R0_MOVE, R1_WAIT00);
}

/* Rests after each attack, then waits for a target near enough; a member of a group also waits until its head has started. */
void cEm20::em_r1_move_wait00_em20()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        act_flag = 0;
        rno2++;
        /* fall through */
    case 1:
        emBaseFlg2 |= EMBASEFLG2_NO_POS_Y;
        if (get_motStopTimer())
            break;
        if (restTime == 0) {
            if (!(emBaseFlg & EMBASEFLG_STAY) && !(emBaseFlg & EMBASEFLG_EVENT_ROOT) && targetOn) {
                if ((emBaseFlg & EMBASEFLG_GENE) || (emBaseFlg & EMBASEFLG_EVENT_ROOT)) { /* the second flag is never set here */
                    setRno01(R0_MOVE, R1_MOVE);
                } else {
                    if (targetDist < searchDist && (!groupManager || ((cEmBase *)groupManager)->get_act_flag() == 1)) {
                        setRno01(R0_MOVE, R1_MOVE);
                        act_flag = 1;
                    }
                    em_r1_sub_battle_bk();
                }
            }
        }
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm20::em_r1_move_move_em20()
{
    VEC move;
    VEC turn;

    emBaseFlg2 |= EMBASEFLG2_MOVE;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 15.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1:
        ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 180.0f * 6.0f);
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (battleDist > targetDist) {
            if (emBaseFlg & EMBASEFLG_STAY)
                setRno01(R0_MOVE, R1_WAIT00);
        }
        em_r1_sub_battle_bk();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        setKyoukouRtn();
        break;
    }
    if (targetOn == 0 && !(emBaseFlg & EMBASEFLG_EVENT_ROOT))
        setRno01(R0_MOVE, R1_WAIT00);
}

/* Charges at the target, spinning, until the player is on the ground or it is exhausted. */
void cEm20::em_r1_move_s_atk01_em20()
{
    VEC move;
    VEC turn;

    u8 se = em_check_WepType_SE();
    em_atk_set(EM_ATK_TYPE_TOSSHIN, ATK_CK_WORK::ATK_ATTR_NONE, se, 1, ATK_CK_WORK::ATK_FLAG_NO_GUARD, ATK_CK_WORK::ATK_FLAG_PASS_ENEMY);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP | EMBASEFLG2_ATK_DASH;
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_TOSSHIN_START, NULL, 0, sequencePtr, MOT_TOSSHIN_START, 0.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        effect_sys.emi_set(EFF_ATK_START, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* begins to spin, for 20 to 24 rounds of the motion */
        motion.setMotion(motionPtr, MOT_TOSSHIN_LOOP, NULL, 0, sequencePtr, MOT_TOSSHIN_LOOP, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        timer = GameRnd() % 5 + 20; /* the number of rounds */
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = 0.7f;
        dmMove[3] = 1.0f;
        SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_TOSSHIN, pos, 0, 0, 0, 0);
        SndSE.seReq3D(voiceBank(), voiceNo + VOICE_S_ATK + 2, pos, 0, 0, 0, 0);
        timer2 = 0;
        timer1 = 0;
        /* fall through */
    case 3: /* keeps spinning towards the target */
        setMotionSpeed(this, 1.8f);
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], turnStep);
        if (motion.moveMotion()) {
            if (--timer <= 0 || (PlCtrl.pPl->dmStatus & PL_DMST_DOWN))
                rno2++;
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_TOSSHIN, pos, 0, 0, 0, 0);
        }
        timer2++;
        VEC step;
        MTX rot;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        capVu0ApplyMatrixXYZ(step, rot, dmMove);
        capVu0AddVectorXYZ(pos, pos, step);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 4: /* comes to a stop */
        motion.setMotion(motionPtr, MOT_TOSSHIN_END, NULL, 0, sequencePtr, MOT_TOSSHIN_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 5: /* at the end of the motion it stands and rests for 300 frames */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            restTime = 300;
            setRno01(R0_MOVE, R1_WAIT00);
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm20::em_r1_sub_battle_bk_em20()
{
    if (targetOn == 1 && (Game.get_pRoom()->gameFrameCnt + uniqueId) % EmCtrl.attackInterval == 0
        && Dest_ck(pos, ang[1], targetPos, PI / 2.0f) && !(PlCtrl.pPl->dmStatus & PL_DMST_DOWN))
        setRno01(R0_MOVE, R1_S_ATK01);
    if (targetOn == 0)
        setRno01(R0_MOVE, R1_WAIT00);
}

void cEm20::sub_main_em20()
{
    if (--restTime < 0)
        restTime = 0;
    if (Game.get_pRoom()->scrNo == STAGE_HONNOUJI_A)
        wallKind = 1; /* uses the walls for the player */
}

void cEm20::em_r1_move_ukagai_l_em20()
{
    setRno01(R0_MOVE, R1_WAIT00);
}

void cEm20::em_r1_move_ukagai_r_em20()
{
    setRno01(R0_MOVE, R1_WAIT00);
}

void cEm20::Initialize_em21()
{
    scale = 1.0f;
    em_base_initialize();
    setRno0123(R0_INIT, 0, 0, 0);
    oba.Oba_init_mat(this, 4.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
}

void cEm20::r0_init_em21()
{
    restTime = 0;
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    if (wep00Ptr) {
        defMotFlg = 0;
        wep00Ptr->attachParent(this, PARTS_HAND_R);
        wep00Ptr->setOyaPtr(this);
    }
    em_base_wep_init();
    emBaseFlg |= EMBASEFLG_FIXED;
    turnStep = PI / 180.0f * 3.0f;
    emflg |= EMFLG_NO_PIYO;
    setRno01(R0_MOVE, R1_WAIT00);
    oba.flag |= cOba::OBA_HEAVY;
}

/* Walks on at once. */
void cEm20::em_r1_move_wait00_em21()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        act_flag = 0;
        rno2++;
        /* fall through */
    case 1:
        emBaseFlg2 |= EMBASEFLG2_NO_POS_Y;
        if (get_motStopTimer())
            break;
        setRno01(R0_MOVE, R1_MOVE);
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Goes to the nearer one of two positions in front of the gate. */
void cEm20::em_r1_move_move_em21()
{
    emBaseFlg2 |= EMBASEFLG2_MOVE;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 15.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1:
        if (emBaseFlg & EMBASEFLG_GENE) {
            if (targetDist > searchDist)
                setMotionSpeed(this, 1.5f);
            else
                setMotionSpeed(this, 1.0f);
        } else if (emBaseFlg & EMBASEFLG_BUKA_ATK) {
            setMotionSpeed(this, 1.3f);
        } else {
            setMotionSpeed(this, 1.0f);
        }
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (group->rootState == cEmGroupInfo::UNIT_WALK) {
            ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 180.0f * 6.0f);
        } else {
            VEC place1 = {684.0f, 150.0f, 1100.0f, 1.0f};
            VEC place2 = {686.0f, 150.0f, 1499.0f, 1.0f};
            VEC diff;

            sceVu0SubVector(diff, pos, place1);
            f32 dist1 = capVu0Sqrt(diff[0] * diff[0] + diff[2] * diff[2]);
            if (dist1 < 20.0f)
                setRno01(R0_MOVE, R1_S_ATK01);
            sceVu0SubVector(diff, pos, place2);
            f32 dist2 = capVu0Sqrt(diff[0] * diff[0] + diff[2] * diff[2]);
            if (dist2 < 30.0f)
                setRno01(R0_MOVE, R1_S_ATK01);
            if (dist1 < dist2)
                ang[1] = Muki_plus_y(pos, place1, ang[1], PI / 180.0f * 15.0f);
            else
                ang[1] = Muki_plus_y(pos, place2, ang[1], PI / 180.0f * 15.0f);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        setKyoukouRtn();
        break;
    }
}

/* Stands at one of the two positions and sets fire to what is there. */
void cEm20::em_r1_move_s_atk01_em21()
{
    VEC move;
    VEC turn;

    u8 se = em_check_WepType_SE();
    em_atk_set(EM_ATK_TYPE_B, ATK_CK_WORK::ATK_ATTR_NONE, se, 1, 0, 0);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_s_atk_1(), NULL, 0, sequencePtr, mot_no_ret_s_atk_1(), 0.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        SndSE.seReq3D(voiceBank(), voiceNo + VOICE_S_ATK + 1, pos, 0, 0, 0, 0);
        timer = 0;
        ukagaiSpeed = 1.0f;
        /* fall through */
    case 1:
        setMotionSpeed(this, ukagaiSpeed);
        if (get_motStopTimer())
            break;
        VEC place1 = {684.0f, 150.0f, 1100.0f, 1.0f};
        VEC place2 = {686.0f, 150.0f, 1499.0f, 1.0f};
        VEC diff;
        sceVu0SubVector(diff, pos, place1);
        f32 dist1 = capVu0Sqrt(diff[0] * diff[0] + diff[2] * diff[2]);
        sceVu0SubVector(diff, pos, place2);
        f32 dist2 = capVu0Sqrt(diff[0] * diff[0] + diff[2] * diff[2]);
        f32 dist;
        if (dist1 < dist2) {
            ang[1] = Muki_plus_y(pos, place1, ang[1], PI / 180.0f * 15.0f);
            dist = dist1;
            if (dist > 30.0f)
                setRno01(R0_MOVE, R1_MOVE);
        } else {
            ang[1] = Muki_plus_y(pos, place2, ang[1], PI / 180.0f * 15.0f);
            dist = dist2;
            if (dist > 40.0f)
                setRno01(R0_MOVE, R1_MOVE);
        }
        timer++;
        if (timer == 24) {
            VEC effPos = {0.0f, 0.0f, dist * 0.6f, 1.0f};
            if (!(emBaseFlg & EMBASEFLG_CLIP)) {
                effect_sys.emi_set(EFF_FIRE, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                SndSE.seReq3D(Game.get_pRoom()->stageBankNo, SE_FIRE, pos, 0, 0, 0, 0);
            }
        }
        if (motion.moveMotion()) {
            timer = 0;
            SndSE.seReq3D(voiceBank(), voiceNo + VOICE_S_ATK + 1, pos, 0, 0, 0, 0);
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm20::em_r1_sub_battle_bk_em21()
{
    if (targetOn == 0)
        setRno01(R0_MOVE, R1_WAIT00);
}

void cEm20::Initialize_em19()
{
    scale = 1.0f;
    em_base_initialize();
    setRno0123(R0_INIT, 0, 0, 0);
    oba.Oba_init_mat(this, 4.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
}

void cEm20::r0_init_em19()
{
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    if (wep00Ptr) {
        defMotFlg = 0;
        wep00Ptr->attachParent(this, PARTS_HAND_R);
        wep00Ptr->setOyaPtr(this);
    }
    em_base_wep_init();
    emBaseFlg |= EMBASEFLG_GAMAN;
    turnStep = PI / 180.0f * 5.0f;
    emflg |= EMFLG_NO_PIYO;
    setRno01(R0_MOVE, R1_WAIT00);
}

/* Raises the hammer slowly and slams it down. */
void cEm20::em_r1_move_s_atk01_em19()
{
    VEC move;
    VEC turn;

    u8 se = em_check_WepType_SE();
    em_atk_set(EM_ATK_TYPE_HAMMER, ATK_CK_WORK::ATK_ATTR_NONE, se, 1,
               ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_NO_ENEMY, 0);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_s_atk_1(), NULL, 0, sequencePtr, mot_no_ret_s_atk_1(), 0.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_HAMMER_START, pos, 0, 0, 0, 0);
        SndSE.seReq3D(voiceBank(), voiceNo + VOICE_S_ATK + (GameRnd() & 1), pos, 0, 0, 0, 0);
        effect_sys.emi_set(EFF_ATK_START, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        rno2++;
        timer = 0;
        ukagaiSpeed = 0.5f; /* here: speed of the attack; it increases until timer = 1, when the hammer has hit the ground */
        timer2 = 0;
        /* fall through */
    case 1:
        if (!get_motStopTimer()) {
            if (timer == 0)
                ukagaiSpeed *= 1.01f;
            setMotionSpeed(this, ukagaiSpeed);
            if (motion.moveMotion()) {
                setRno01(R0_MOVE, R1_MOVE);
                if ((GameRnd() & 1) && battleDist > targetDist) {
                    if (GameRnd() & 1)
                        setRno01(R0_MOVE, R1_UKAGAI_L);
                    else
                        setRno01(R0_MOVE, R1_UKAGAI_R);
                }
            }
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
        }
        if (motion.motion[MOTION_HALF_0].seqFlag & SEQ_HAMMER) {
            if (wep00Ptr) {
                wep00Ptr->atk_req(atk, atkPower, atkPowerAdd);
                if (!(emBaseFlg & EMBASEFLG_CLIP))
                    effect_sys.emi_set(EFF_HAMMER, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_HAMMER, pos, 0, 0, 0, 0);
            CamWork.Start_Shake_Camera();
            timer = 1;
            ukagaiSpeed = 1.0f;
            timer2 = 1;
        }
        if (timer2 == 1) { /* the ground shakes: the enemies flinch, the player and his allies are launched into the air,
                              whoever swings the hammer */
            timer2 = 0;
            ATK_CK_WORK work;
            work.range = 25.0f;
            work.type = EM_ATK_TYPE_HAMMER;
            work.flag = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_PASS_FRIEND
                        | ATK_CK_WORK::ATK_FLAG_PASS_PL;
            work.se = ATK_CK_WORK::ATK_SE_NONE;
            work.no = 1;
            work.kind = ATK_CK_WORK::ATK_KIND_NOKE;
            work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
            work.basaraUpTime = 0;
            work.power = 3000.0f;
            Attack_ck(*this, pos, pos, work);
            work.flag = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_PASS_ENEMY;
            work.kind = ATK_CK_WORK::ATK_KIND_FLY;
            Attack_ck(*this, pos, pos, work);
        }
        break;
    }
}

void cEm20::em_r1_sub_battle_bk_em19()
{
    if (targetOn == 1 && (Game.get_pRoom()->gameFrameCnt + uniqueId) % EmCtrl.attackInterval == 0
        && battleDist > targetDist && (int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate
        && Dest_ck(pos, ang[1], targetPos, PI / 6.0f) && EmCtrl.attackWait == 0) {
        battleWait = 150;
        EmCtrl.attackWait = 140;
        setRno01(R0_MOVE, R1_S_ATK01);
    }
    if (targetOn == 0)
        setRno01(R0_MOVE, R1_WAIT00);
}

void cEm20::em_r1_move_ukagai_l_em19()
{
    VEC move;
    VEC turn;

    emBaseFlg2 |= EMBASEFLG2_UKAGAI;
    switch (rno2) {
    case 0: /* begins, for three to six rounds of the motion */
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        timer = (GameRnd() & 3) + 2;
        ukagaiSpeed = 0.2f;
        /* fall through */
    case 1: /* looks at the target, faster and faster; then it goes the other way round, or after the target when that is too far away */
        ukagaiSpeed *= 1.01f;
        if (ukagaiSpeed > 0.7f)
            ukagaiSpeed = 0.7f;
        setMotionSpeed(this, ukagaiSpeed);
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], turnStep);
        if (motion.moveMotion()) {
            if (--timer < 0)
                setRno01(R0_MOVE, R1_UKAGAI_R);
            if (targetDist > battleDist * 2.0f)
                setRno01(R0_MOVE, R1_MOVE);
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        em_r1_sub_battle_bk();
        break;
    }
}

void cEm20::em_r1_move_ukagai_r_em19()
{
    VEC move;
    VEC turn;

    emBaseFlg2 |= EMBASEFLG2_UKAGAI;
    switch (rno2) {
    case 0: /* begins, for three to six rounds of the motion */
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT | _Motion::FLAG_REVERSE);
        rno2++;
        timer = (GameRnd() & 3) + 2;
        ukagaiSpeed = 0.2f;
        /* fall through */
    case 1: /* as in em_r1_move_ukagai_l_em19(), but it looks where it goes */
        ukagaiSpeed *= 1.01f;
        if (ukagaiSpeed > 0.7f)
            ukagaiSpeed = 0.7f;
        setMotionSpeed(this, ukagaiSpeed);
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, movePos, ang[1], turnStep);
        if (motion.moveMotion()) {
            if (--timer < 0)
                setRno01(R0_MOVE, R1_UKAGAI_L);
            if (targetDist > battleDist * 2.0f)
                setRno01(R0_MOVE, R1_MOVE);
        }
        em_r1_sub_battle_bk();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm20::Initialize_em18()
{
    scale = 1.0f;
    em_base_initialize();
    setRno0123(R0_INIT, 0, 0, 0);
    oba.Oba_init_mat(this, 4.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
}

void cEm20::r0_init_em18()
{
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    if (wep00Ptr) {
        wep00Ptr->attachParent(this, PARTS_HAND_R);
        wep00Ptr->setOyaPtr(this);
    }
    setRno01(R0_MOVE, R1_WAIT00);
    em_base_wep_init();
    oba.flag |= cOba::OBA_HEAVY;
    dustWait = 0;
    emBaseFlg |= EMBASEFLG_GAMAN;
}

/* Waits, and throws its rock when the target is near enough; if the target is not in front of it, it turns first. */
void cEm20::Em18_r1_move_wait_em18()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f,
                         _Motion::FLAG_ROOT_MOVE);
        timer3 = 10;
        rno2++;
        /* fall through */
    case 1: /* stands for ten frames, then looks for the target */
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (timer3 == 0) {
            if (!(emBaseFlg & EMBASEFLG_STAY) && !(emBaseFlg & EMBASEFLG_EVENT_ROOT) && target
                && capVu0LengthABnotY(pos, target->pos) < battleDist
                && (int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate) {
                if (tobiNo != -1)
                    TobiCtrl.Tobi_Cancel(tobiNo);
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_IWA, this, PARTS_HAND_R);
                if (tobiNo != -1)
                    setRno01(R0_MOVE, R1_B_ATK01);
                else
                    rno2++;
            }
            if (!Dest_ck(pos, ang[1], targetPos, PI / 180.0f * 15.0f))
                setRno01(R0_MOVE, R1_MOVE);
        } else {
            timer3--;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* no projectile was free: tries again every frame */
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (tobiNo != -1)
            TobiCtrl.Tobi_Cancel(tobiNo);
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_IWA, this, PARTS_HAND_R);
        if (tobiNo != -1)
            setRno01(R0_MOVE, R1_B_ATK01);
        if (!(emBaseFlg & EMBASEFLG_STAY) && !(emBaseFlg & EMBASEFLG_EVENT_ROOT)
            && !Dest_ck(pos, ang[1], targetPos, PI / 180.0f * 15.0f))
            setRno01(R0_MOVE, R1_MOVE);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Turns to the target. */
void cEm20::Em18_r1_move_move_em18()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 60.0f,
                         MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1:
        if (!(emBaseFlg & EMBASEFLG_STAY) && !(emBaseFlg & EMBASEFLG_EVENT_ROOT))
            ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 2.0f);
        if (motion.moveMotion() && Dest_ck(pos, ang[1], targetPos, PI / 180.0f * 10.0f))
            setRno01(R0_MOVE, R1_WAIT00);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* EM_TYPE_IWA throws its rock: the motion triggers em_Tobi_Shot_em18(). */
void cEm20::em_r1_move_b_atk01()
{
    VEC move;
    VEC turn;

    if (emType == EM_TYPE_IWA) {
        switch (rno2) {
        case 0:
            motion.setMotion(motionPtr, mot_no_ret_b_atk_1(), NULL, 0, sequencePtr, mot_no_ret_b_atk_1(), 0.0f, 30.0f,
                             _Motion::FLAG_ROOT_MOVE);
            setMotionSpeed(this, 1.5f);
            SndSE.seReq3D(voiceBank(), voiceNo + VOICE_S_ATK + (GameRnd() & 1), pos, 0, 0, 0, 0);
            rno2++;
            /* fall through */
        case 1:
            if (get_motStopTimer())
                break;
            if (motion.moveMotion())
                setRno01(R0_MOVE, R1_S_ATK01);
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
            break;
        }
    } else {
        cEm02::em_r1_move_b_atk01();
    }
}

/* Picks up the next rock. */
void cEm20::Em18_r1_move_atk_wait_em18()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_IWA_ATK_WAIT, NULL, 0, sequencePtr, MOT_IWA_ATK_WAIT, 0.0f, 60.0f,
                         _Motion::FLAG_ROOT_MOVE);
        setMotionSpeed(this, 1.5f);
        if (wep00Ptr)
            wep00Ptr->Show();
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (dustWait == 0) {
            if (dustOn) {
                if (wep00Ptr)
                    effect_sys.emi_set(EFF_COM_IWA_DUST, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                dustWait = 3;
            }
        } else {
            dustWait--;
        }
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_WAIT00);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm20::check_Seq_Original_em18(u32 seqFlag, u32 group)
{
    if (seqFlag & SEQ_IWA)
        effect_sys.emi_set(EFF_COM_IWA_THROW, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    if (seqFlag & SEQ_IWA_DUST_ON)
        dustOn = 1;
    if (seqFlag & SEQ_IWA_DUST_OFF)
        dustOn = 0;
}

/* Throws the rock that it holds. */
void cEm20::em_Tobi_Shot_em18()
{
    TOBI_ATTACK_DATA data;

    if (wep00Ptr) {
        wep00Ptr->Hide();
        copyMtx(data.mat, wep00Ptr->getPartsPtr(PARTS_ROOT)->getWMat2());
    } else {
        copyMtx(data.mat, getPartsPtr(PARTS_ROOT)->getWMat2());
    }
    data.atk.range = 0.01f;
    data.atk.power = atkPower + atkPowerAdd;
    data.atk.type = ATK_CK_WORK::ATK_TYPE_TAMA;
    data.atk.no = 1;
    data.atk.kind = ATK_CK_WORK::ATK_KIND_NOKE;
    data.atk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    data.atk.flag = ATK_CK_WORK::ATK_FLAG_NO_ENEMY | ATK_CK_WORK::ATK_FLAG_08;
    data.atk.se = em_check_WepType_SE();
    TobiCtrl.Tobi_Control(tobiNo, data.mat);
    VEC to;
    to[0] = 0.0f;
    to[1] = 10.0f;
    to[2] = 0.0f;
    to[3] = 1.0f;
    capVu0AddVectorXYZ(to, targetPos, to);
    TobiCtrl.Tobi_Shot(tobiNo, data, &to);
    tobiNo = -1;
}
