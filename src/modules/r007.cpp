/* The battle against Chosogabe on his island. Six guns of a fortress shell the player, and a war machine guards the last part of the way. */
#include "r007.h"
#include "Damage.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScrSet.h"
#include "cScroll.h"
#include "cSndSE.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"
#include "libc.h"
#include "main.h"
#include "sub.h"

enum
{
    UNIT_CHOSOGABE = 9,
    UNIT_RESCUE_A = 12,
    UNIT_RESCUE_B = 13,
    UNIT_RESCUE_C = 14,
    UNIT_RESCUE_D = 15,
    UNIT_RESCUE_E = 16,
    UNIT_FORT = 21,     /* the fortress with the guns */
    UNIT_ATAT = 27,     /* the war machine */
    WALL_ATAT = 7,
    MDL_BATTERY = 1,    /* the first of the six guns (cScrSet::mdl) */
    MDL_ATAT_WALL = 7,
    EFF_SHELL_HIT = 1038, /* the explosion of a shell on the ground */
    EFF_GUN_FIRE = 1039   /* fire and smoke at the muzzle */
};

/* The leaders with an event of their own */
enum
{
    EM_CHOSOGABE = 382,
    EM_FORT = 528,
    EM_ATAT = 737
};

/* The messages of the room */
enum
{
    MSG_START_0 = 200,
    MSG_START_1 = 201,
    MSG_START_LAST = 202, /* "Defeat Arslan!", which is Chosogabe */
    MSG_BATTERY_0 = 203,  /* Chosogabe boasts of his fortress */
    MSG_BATTERY_1 = 204,
    MSG_BATTERY_2 = 205,
    MSG_FORT_NAVI = 206,     /* once the fortress is taken, the guns are silent too */
    MSG_BATTERY_END_0 = 207, /* the fortress has fallen */
    MSG_BATTERY_END_1 = 208,
    MSG_BATTERY_END_LAST = 209,
    MSG_ATAT_DIE = 210, /* Chosogabe complains about what the machine has cost */
    MSG_FORT_NEAR = 211 /* protect the fortress! */
};

/* The sounds of the stage */
enum
{
    SE_GUN = 0,
    SE_SHELL_AIM = 1, /* an aimed shell is on its way */
    SE_SHELL = 3,     /* 3 and 4 alternate; so do the two sounds of SE_WAY_0 and of SE_WAY_1 */
    SE_SHELL_HIT = 6, /* an aimed shell comes down */
    SE_WAY_0 = 32,    /* near the start of the stage */
    SE_WAY_1 = 34,    /* still nearer to the start */
    SE_BAKUHATU = 210 /* EmCtrl.dmSeBankNo: an explosion */
};

/* The leaders whose EM_INFO is kept in emInfo. */
u32 emuid_tbl[r007::EM_INFO_NUM] = { 1, 106, 181, 247, 273, 290, 315, 341, 357, 382, 484, 495, 506, 517, 528, 580, 591, 602, 737 };
/* Not used: a flag for each of them. */
u32 evflag_tbl[r007::EM_INFO_NUM] = { 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28 };

static r007::FIRE_TBL fireTbl0[] = { { 1, 120 }, { 2, 120 }, { 1, 120 }, { 2, 0 } };
static r007::FIRE_TBL fireTbl1[] = { { 1, 120 }, { 2, 120 }, { 3, 0 } };
static r007::FIRE_TBL fireTbl2[] = { { 2, 120 }, { 1, 120 }, { 2, 0 } };
static r007::FIRE_TBL fireTbl3[] = { { 2, 120 }, { 1, 120 }, { 1, 120 }, { 3, 0 } };
static r007::FIRE_TBL fireTbl4[] = { { 3, 120 }, { 2, 120 }, { 1, 0 } };
static r007::FIRE_TBL fireTbl5[] = { { 3, 120 }, { 3, 120 }, { 3, 0 } };
static r007::FIRE_TBL *fireTbl[] = { fireTbl0, fireTbl1, fireTbl2, fireTbl3, fireTbl4, fireTbl5 };
/* Where the shells hit when the player is in front of the field or behind it: x and z. */
static f32 firePosFront[] = { 2202.0f, 2362.0f, 1913.0f, 2441.0f, 1764.0f, 2277.0f, 1525.0f, 2244.0f, 1404.0f, 2233.0f, 1259.0f, 2175.0f };
static f32 firePosBack[] = { 2451.0f, 5547.0f, 2256.0f, 5348.0f, 1983.0f, 5284.0f, 1859.0f, 5525.0f, 1510.0f, 5590.0f,
                             1224.0f, 5544.0f, 1136.0f, 5261.0f, 811.0f, 5589.0f, 789.0f, 5352.0f, 890.0f, 5266.0f };
/* The chance of an aimed shell in percent, by the number of fire lists in a row without an aimed shell (missNum). */
static f32 aimRate[] = { 0.0f, 20.0f, 35.0f, 45.0f, 50.0f, 100.0f, -1.0f };

void cR007_EV0704::Event_Init()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cR007_EV0704::Event_End()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
    Scenario->call_Msg(MSG_BATTERY_0, 0);
    Scenario->call_Msg(MSG_BATTERY_1, 0);
    Scenario->call_Msg(MSG_BATTERY_2, 0);
    Scenario->call_Msg(MSG_FORT_NAVI, 0);
    for (int i = 0; i < r007::BATTERY_NUM; i++)
        pScrSetWork->mdl[MDL_BATTERY + i]->Forced_Hide_Off();
    r007 *room = (r007 *)Scenario.room;
    room->start_Battery();
    room->set_Battery();
    Flg_on(Sys.roomFlag, r007::FLAG_BATTERY);
}

void cR007_EV0710::Event_End()
{
    if (!Flg_ck(Sys.roomFlag, r007::FLAG_ATAT)) {
        Scenario->call_Msg(MSG_BATTERY_END_0, 0);
        Scenario->call_Msg(MSG_BATTERY_END_1, 0);
        Scenario->call_Msg(MSG_BATTERY_END_LAST, 0);
        Flg_on(Sys.roomFlag, r007::FLAG_BATTERY_END);
        Flg_on(Sys.roomFlag, r007::FLAG_BGM_WAIT);
    }
    Scenario->set_SpecialMission(1);
}

void cR007_ATAT_SET::Event_Init()
{
    Scenario->change_StageBGM(33, 50, 40, 1);
    Flg_on(Sys.roomFlag, r007::FLAG_ATAT);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
    pEmGroupInfo->Set_MaviWall(WALL_ATAT, 1, false);
    pScrSetWork->mdl[MDL_ATAT_WALL]->Forced_Hide_Off();
    Flg_on(Sys.roomFlag, r007::FLAG_BATTERY_END);
    Flg_off(Sys.roomFlag, r007::FLAG_BGM_WAIT);
    Scenario->Cancel_TimeEvent(r007::FLAG_BGM);
    Flg_off(Sys.roomFlag, r007::FLAG_BGM);
    pEmGroupInfo->unitDispSet(UNIT_FORT, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_FORT, 0, 0);
}

void cR007_ATAT_SET::Event_End()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
    Scenario->revive_Hit_Obj_Event(r007::FLAG_ATAT_SET, 0);
    pEmGroupInfo->unitDispSet(UNIT_ATAT, 1);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_ATAT, 1, cEmGroupInfo::ROOT_LOOP | cEmGroupInfo::ROOT_NO_WARP, 1.0f);
    Scenario->revive_Dead_or_Alive(r007::FLAG_ATAT_DIE, 1);
}

void cR007_ATAT_SET::Event_FinalEnd()
{
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ATAT, 1, 1);
}

void cR007_ATAT_DIE::Event_End()
{
    Scenario->revive_Dead_or_Alive(r007::FLAG_BOSS_DIE, 1);
    Flg_on(Sys.roomFlag, r007::FLAG_BOSS_SET);
}

void cR007_BOSS_SET::Event_Init()
{
    Scenario->change_StageBGM(42, 60, 100, 1);
}

void cR007_BOSS_SET::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_CHOSOGABE, 1);
}

void cR007_BOSS_DIE::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

r007::r007()
{
}

r007::~r007()
{
}

/* Chosogabe is on the map from the start, but not yet on the field; the war machine is neither. The guns start after the
   first messages (FLAG_BATTERY_START). */
void r007::r_Initialize()
{
    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_START_1, -1);
    set_StMsg(MSG_START_LAST, -1);
    set_All_Event_Num(6);
    set_Event(FLAG_FORT_DIE, &ev0710, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_ATAT_SET, &evAtatSet, 2104, 2358, NULL);
    set_Event(FLAG_BOSS_SET, &evBossSet, 2106, 2359, NULL);
    set_Event(FLAG_ATAT_DIE, &evAtatDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_BOSS_DIE, &evBossDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_BATTERY_START, &ev0704, 2102, 2306, NULL);
    set_Evt_Spflag(FLAG_BOSS_DIE, cREvt::SPFLAG_LAST_EVENT, 1);
    pEmGroupInfo->unitDispSet(UNIT_CHOSOGABE, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_CHOSOGABE, 1, 0);
    pEmGroupInfo->unitDispSet(UNIT_FORT, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_FORT, 1, 0);
    pEmGroupInfo->unitDispSet(UNIT_ATAT, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ATAT, 0, 0);

    HOESETONLY hitObj[1] = { { FLAG_ATAT_SET, 8, HIT_OBJ_NORMAL } };
    set_Hit_Obj_Event(1, hitObj);

    CHRCHCKSETONLY deadOrAlive[8] = {
        { 273, FLAG_DEAD_A, CHR_CHECK_ON },
        { 290, FLAG_DEAD_B, CHR_CHECK_ON },
        { 315, FLAG_DEAD_C, CHR_CHECK_ON },
        { 341, FLAG_DEAD_D, CHR_CHECK_ON },
        { 357, FLAG_DEAD_E, CHR_CHECK_ON },
        { EM_FORT, FLAG_FORT_DIE, CHR_CHECK_ON },
        { EM_ATAT, FLAG_ATAT_DIE, 0 },
        { EM_CHOSOGABE, FLAG_BOSS_DIE, 0 }
    };
    set_Dead_or_Alive(8, deadOrAlive);

    GENESETONLY gene[5] = { { 484, 1 }, { 495, 2 }, { 506, 3 }, { 517, 4 }, { 1007, 5 } };
    set_Generater(5, gene);

    Flg_on(Sys.roomFlag, FLAG_START_MSG_END);
    pEmGroupInfo->Set_MaviWall(WALL_ATAT, 0, true);
    pScrSetWork->mdl[MDL_ATAT_WALL]->Forced_Hide_On();
    field_0x480 = 0;
    seTimer = 0;
    seCycle = (u32)(GameRand_set_sp0_1() * 60.0f) + 150;
    seNo = 0;
    field_0x48d = 0;
    Set_TimeEvent(FLAG_SHELL_SE, (u32)(GameRand_set_sp0_1() * 330.0f) + 30);
    set_Battery();
    copyVec(oldPlPos, pPl->getWMat2()[3]);
    fire_ctrl_init();
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(EM_FORT, cEmGroupInfo::KEY_ATAT, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_FORT, cEmGroupInfo::NAVI_DRAW_ATAT, 1);
    for (int i = 0; i < EM_INFO_NUM; i++)
        emInfo[i] = pEmGroupInfo->getEmGroup_Unique_em_id(emuid_tbl[i]);
}

void r007::r_Release()
{
}

void r007::r_Move()
{
    gameFrame = Game.get_pRoom()->gameFrameCnt;
    if (!Flg_ck(Sys.roomFlag, FLAG_START_MSG_END) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_START_LAST) != 1) {
        Flg_on(Sys.roomFlag, FLAG_START_MSG_END);
        Flg_on(Sys.roomFlag, FLAG_BATTERY_START);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_FORT_MSG)) {
        VEC pos;

        copyVec(pos, pPl->getWMat2()[3]);
        if (pos[2] < 3200.0f) {
            call_Msg(MSG_FORT_NEAR, 0);
            Flg_on(Sys.roomFlag, FLAG_FORT_MSG);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_BGM_WAIT) && MSG_BEGUN(MSG_BATTERY_END_LAST)) {
        Set_TimeEvent(FLAG_BGM, 180);
        Flg_off(Sys.roomFlag, FLAG_BGM_WAIT);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_BGM)) {
        if (!Flg_ck(Sys.roomFlag, FLAG_ATAT))
            Scenario->change_StageBGM(30, 80, 130, 1);
        Flg_off(Sys.roomFlag, FLAG_BGM);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_ATAT_DIE_MSG) && die_check(EM_INFO_ATAT)) {
        call_Msg(MSG_ATAT_DIE, 0);
        Flg_on(Sys.roomFlag, FLAG_ATAT_DIE_MSG);
    }
    checkRescue();
    checkMsgNaviMapEffect();
    ctrl_Battery();
    fire_ctrl_move();
}

void r007::r_NotStopPause_Move()
{
    SEMove();
}

/* Every 150 to 209 frames the sounds of the start of the stage, if the player is near it; at random the shells that fall around him. */
void r007::SEMove()
{
    u32 frame = Sys.vsyncCount % seCycle;

    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_END)) {
        seTimer = frame;
        return;
    }
    if (frame <= seTimer) {
        VEC pos;

        copyVec(pos, pPl->getWMat2()[3]);
        if (pos[2] > 5640.0f)
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), seNo + SE_WAY_1, 0);
        if (pos[2] > 5450.0f)
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), seNo + SE_WAY_0, 0);
        seNo ^= 1;
        seCycle = (u32)(GameRand_set_sp0_1() * 60.0f) + 150;
    }
    seTimer = frame;
    if (Flg_ck(Sys.roomFlag, FLAG_SHELL_SE) && Flg_ck(Sys.roomFlag, FLAG_BATTERY) && !Flg_ck(Sys.roomFlag, FLAG_BATTERY_END)) {
        if (check_player_side() == PL_SIDE_IN) {
            VEC pos = { 0.0f, 0.0f, 0.0f, 0.0f };

            pos[2] = GameRand_set_sp0_1() * 50.0f + 50.0f;
            rotVector(pos, pos, GameRand_set_sp1_1() * PI);
            sceVu0AddVector(pos, pPl->getWMat2()[3], pos);
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), seNo + SE_SHELL, pos, 0, 0, 0, 0);
            seNo ^= 1;
        }
        Set_TimeEvent(FLAG_SHELL_SE, (u32)(GameRand_set_sp0_1() * 330.0f) + 30);
        Flg_off(Sys.roomFlag, FLAG_SHELL_SE);
    }
}

void r007::StartEvt_End()
{
    Flg_off(Sys.roomFlag, FLAG_START_MSG_END);
}

/* Called every frame for each effect that the room starts again and again (SEF_TIMER_TOP). Every 690 frames its own
   countdown (frame) begins at a random number; 1 is returned when it ends, and the effect flashes. */
int r007::room_TimeEffect(u32 no, u32 &frame)
{
    u32 time = gameFrame;

    /* three groups flash in turn, a third of the cycle apart */
    if (no & 0x200) {
        time = 230;
        time += gameFrame;
    }
    if (no & 0x400) {
        time = 460;
        time += gameFrame;
    }
    if (time % 690 == 0)
        frame = GameRnd() + 10;
    int flash = frame == 1;
    if (frame)
        frame--;
    return flash;
}

void r007::fire_ctrl_init()
{
    for (u32 i = 0; i < FIRE_CTRL_NUM; i++) {
        fireCtrl[i].step = FIRE_WAIT;
        fireCtrl[i].fireStep = FIRE_VOLLEY_INIT;
        fireCtrl[i].missNum = 0;
        fireCtrl[i].side = PL_SIDE_IN;
        fireCtrl[i].wait = 0;
        fireCtrl[i].field_0x06 = 0;
        fireCtrl[i].num = 0;
        fireCtrl[i].hit = 0;
        fireCtrl[i].aim = 0;
    }
}

void r007::fire_ctrl_move()
{
    fire_mekura(&fireCtrl[1]);
}

int r007::check_player_side()
{
    VEC pos;

    copyVec(pos, pPl->getWMat2()[3]);
    if (pos[2] < 2100.0f)
        return PL_SIDE_FRONT;
    if (pos[2] > 5600.0f)
        return PL_SIDE_BACK;
    return PL_SIDE_IN;
}

/* The guns of the fortress fire at the player, one random list of volleys (fireTbl) after the other, until
   FLAG_BATTERY_END. Most shells only fall near him. An aimed one follows a warning sound and hits where he was at that
   moment; its chance grows with each list without one (aimRate). If he is in front of the field or behind it, the shells
   fall at fixed positions. No shot during a super combo. */
void r007::fire_mekura(FIRE_CTRL_W *w)
{
    if (pPl->plStatus & PL_STATUS_SP_COMBO)
        return;
    switch (w->step) {
    case FIRE_WAIT:
        if (Flg_ck(Sys.roomFlag, FLAG_BATTERY))
            w->step++;
        break;
    case FIRE_ACT:
        if (Flg_ck(Sys.roomFlag, FLAG_BATTERY_END)) {
            w->step++;
            stop_Battery();
            break;
        }
        switch (w->fireStep) {
        case FIRE_VOLLEY_INIT:
            w->wait = GameRnd() % 180 + 180;
            w->fireStep++;
            w->tbl = fireTbl[GameRnd() % 6];
            /* fall through */
        case FIRE_VOLLEY_AIM:
            if (--w->wait > 100) /* 100 frames before the first shot it is decided whether one is aimed */
                break;
            w->side = check_player_side();
            if (w->side == PL_SIDE_IN && !w->hit) {
                if (GameRand_set_sp0_1() * 100.0f < aimRate[w->missNum]) {
                    SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_SHELL_AIM, pPl->getWMat2()[3], 0, 0, 0, 0);
                    w->aim = 1;
                }
            }
            copyVec(w->pos, pPl->getWMat2()[3]);
            w->num = w->tbl->num;
            w->fireStep++;
            break;
        case FIRE_VOLLEY_WAIT:
            if (--w->wait > 0)
                break;
            if (w->aim)
                w->side = PL_SIDE_IN;
            else
                w->side = check_player_side();
            w->fireStep++;
            break;
        case FIRE_VOLLEY_SHOT: {
            FIRE_TBL *tbl = w->tbl;
            u32 bankNo = EmCtrl.dmSeBankNo;

            SndSE.seReq3D(bankNo, SE_BAKUHATU, pPl->getWMat2()[3], 0, 0, 0, 0);
            u8 no;
            u16 wait;
            switch (w->side) {
            case PL_SIDE_FRONT:
                no = GameRnd() % 6;
                w->pos[0] = firePosFront[no * 2];
                w->pos[2] = firePosFront[no * 2 + 1];
                w->pos[1] = GetPosY(w->pos, ATARI_GROUND_PL);
                effect_sys.emi_set(EFF_SHELL_HIT, w->pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            case PL_SIDE_BACK:
                no = GameRnd() % 10;
                w->pos[0] = firePosBack[no * 2];
                w->pos[2] = firePosBack[no * 2 + 1];
                w->pos[1] = GetPosY(w->pos, ATARI_GROUND_PL);
                effect_sys.emi_set(EFF_SHELL_HIT, w->pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            default:
                if (w->aim) {
                    w->pos[1] = GetPosY(w->pos, ATARI_GROUND_PL);
                    set_BatteryAtk(w->pos, 3000.0f);
                    SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_SHELL_HIT, w->pos, 0, 0, 0, 0);
                    w->aim = 0;
                    w->hit = 1;
                } else {
                    VEC offset = { 0.0f, 0.0f, 0.0f, 0.0f };
                    VEC dir;

                    offset[2] = GameRand_set_sp0_1() * 40.0f + 20.0f;
                    copyVec(dir, CamWork.get_dir());
                    if (dir[0] != 0.0f || dir[2] != 0.0f) {
                        f32 angle = atan2f(dir[0], dir[2]);
                        angle += GameRand_set_sp1_1() * (PI / 2.0f);
                        if (angle >= PI)
                            angle -= PI;
                        else if (angle <= -PI)
                            angle += PI;
                        rotVector(offset, offset, angle);
                    }
                    sceVu0AddVector(w->pos, offset, pPl->getWMat2()[3]);
                    w->pos[1] = GetPosY(w->pos, ATARI_GROUND_PL);
                }
                effect_sys.emi_set(EFF_SHELL_HIT, w->pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            }
            if (--w->num) {
                w->wait = (u32)(GameRand_set_sp0_1() * 6.0f) + 7;
                w->fireStep = FIRE_VOLLEY_WAIT;
            } else if ((wait = tbl->wait) != 0) {
                w->wait = wait;
                w->fireStep = FIRE_VOLLEY_AIM;
                w->tbl = tbl + 1;
            } else {
                w->wait = 0;
                w->fireStep = FIRE_VOLLEY_INIT;
                if (w->hit) {
                    w->hit = 0;
                    w->missNum = 0;
                } else if (w->missNum < 5) {
                    w->missNum++;
                }
            }
            break;
        }
        }
        break;
    case FIRE_END:
        break;
    }
}

void r007::set_Battery()
{
    for (u32 i = 0; i < BATTERY_NUM; i++) {
        battery[i].mdl = (cScrSetMdlWait *)pScrSetWork->mdl[MDL_BATTERY + i];
        battery[i].wait = i * 60;
        battery[i].state = BATTERY_MDL_WAIT;
        battery[i].fire = 0;
        battery[i].field_0x02 = 0;
        battery[i].mdl->motion.setMotion(battery[i].mdl->motionPtr, 0, NULL, 0, battery[i].mdl->sequencePtr, 0, 0.0f, 0.0f, 
                                       _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
    }
}

void r007::ctrl_Battery()
{
    if (batteryState != BATTERY_OFF) {
        int busy = batteryState != BATTERY_STOP;

        for (u32 i = 0; i < BATTERY_NUM; i++) {
            if (battery[i].state == BATTERY_MDL_FIRE) {
                move_Battery(&battery[i]);
                busy = 1;
            } else if (batteryState != BATTERY_STOP) {
                if (battery[i].wait == 0) {
                    battery[i].state = BATTERY_MDL_FIRE;
                    battery[i].fire = 1;
                } else {
                    battery[i].wait--;
                }
            }
        }
        if (!busy)
            batteryState = BATTERY_OFF;
    }
}

void r007::move_Battery(BATTERY_MDL *battery)
{
    if (battery->fire == 1) {
        cParts *muzzle = battery->mdl->getPartsPtr(2);

        effect_sys.emi_set(EFF_GUN_FIRE, NULL, NULL, &muzzle->worldMat[0], battery->mdl, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        battery->fire = 0;
        SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_GUN, muzzle->worldMat[0][3], 0, 0, 0, 0);
    }
    if (battery->mdl->motion.moveMotion()) {
        battery->wait = (GameRnd() & 127) + 100;
        battery->state = BATTERY_MDL_WAIT;
    }
    VEC pos;
    VEC ang;
    battery->mdl->motion.getNullMove(pos, ang, false);
    battery->mdl->motion.addNullMove(pos, ang);
    battery->mdl->PartsWorldCalc();
}

int r007::check_Plmove()
{
    f32 length = capVu0LengthAB(pPl->getWMat2()[3], oldPlPos);

    copyVec(oldPlPos, pPl->getWMat2()[3]);
    if (length < 50.0f)
        return 1;
    return 0;
}

void r007::set_BatteryAtk(f32 *pos, f32 power)
{
    ATK_CK_WORK atk;

    atk.power = power;
    atk.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    atk.flag = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08;
    atk.range = 30.0f;
    atk.type = ATK_CK_WORK::ATK_TYPE_EM_B;
    atk.no = 0;
    atk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    atk.se = ATK_CK_WORK::ATK_SE_NONE;
    Attack_ck_no_enemy(pos, atk);
}

void r007::checkMsgNaviMapEffect()
{
    cCockpit *cockpit = Game.get_pRoom()->get_pCockpit();

    if (cockpit->isMsgPlay(MSG_START_LAST)) {
        if (!Flg_ck(Sys.roomFlag, FLAG_BOSS_NAVI)) {
            pEmGroupInfo->setNaviMapEffect(UNIT_CHOSOGABE, cEmGroupInfo::NAVI_EFFECT_SHORT);
            Flg_on(Sys.roomFlag, FLAG_BOSS_NAVI);
        }
    } else if (cockpit->isMsgPlay(MSG_FORT_NAVI)) {
        if (!Flg_ck(Sys.roomFlag, FLAG_FORT_NAVI)) {
            pEmGroupInfo->setNaviMapEffect(UNIT_FORT, cEmGroupInfo::NAVI_EFFECT_SHORT);
            Flg_on(Sys.roomFlag, FLAG_FORT_NAVI);
        }
    }
}

/* Reinforcements: after each of the five defeats FLAG_DEAD_A to _E they come with a chance of 75%, as soon as their message is shown. */
void r007::checkRescue()
{
    int engun = 0;

    if (Flg_ck(Sys.roomFlag, FLAG_DEAD_A)) {
        Flg_off(Sys.roomFlag, FLAG_DEAD_A);
        if (GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_A_WAIT);
            engun = 1;
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_DEAD_B)) {
        Flg_off(Sys.roomFlag, FLAG_DEAD_B);
        if (GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_B_WAIT);
            engun = 1;
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_DEAD_C)) {
        Flg_off(Sys.roomFlag, FLAG_DEAD_C);
        if (GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_C_WAIT);
            engun = 1;
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_DEAD_D)) {
        Flg_off(Sys.roomFlag, FLAG_DEAD_D);
        if (GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_D_WAIT);
            engun = 1;
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_DEAD_E)) {
        Flg_off(Sys.roomFlag, FLAG_DEAD_E);
        if (GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_E_WAIT);
            engun = 1;
        }
    }

    if (engun && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN_TOUTYAKU))
        call_EngunToutyaku();

    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_A_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_A_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_A);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_A, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_A, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_B_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_B_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_B);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_B, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_B, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_C_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_C_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_C);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_C, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_C, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_D_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_D_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_D);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_D, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_D, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_E_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_E_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_E);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_E, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_E, 1, 1);
    }
}
