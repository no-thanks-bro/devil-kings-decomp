/* The battle against Ieyasu. His giant Tadakatu hunts the player until gate 2 or 3 is open; then he guards the way ahead. */
#include "r006.h"
#include "cCamera.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScrSet.h"
#include "em_sub.h"
#include "global.h"
#include "main.h"
#include "sub_draw.h"

enum
{
    EM_TADAKATU = 767,
    EM_IEYASU = 768,
    UNIT_TADAKATU = 8,
    UNIT_IEYASU = 9,
    UNIT_VICTIM_0 = 12, /* the allies that Tadakatu wipes out */
    UNIT_VICTIM_1 = 13,
    UNIT_ENGUN = 15     /* 15 to 19: the first always comes, each of the others by chance */
};

/* The captains of the gates */
enum
{
    EM_GATE_0 = 284,
    EM_GATE_2 = 732,
    EM_GATE_3 = 395,
    EM_GATE_4 = 478
};

/* The messages of the room */
enum
{
    MSG_START_0 = 200,
    MSG_START_1 = 201,
    MSG_GATE_0_0 = 202, /* Ieyasu sends Tadakatu out */
    MSG_GATE_0_1 = 204, /* no text, like the next one */
    MSG_GATE_0_2 = 205,
    MSG_GATE_0_3 = 206,    /* the allies see who he is */
    MSG_GATE_0_LAST = 207, /* an allied unit is wiped out */
    MSG_RAGE = 208,        /* 208 to 212: no text */
    MSG_GUARD_0 = 213,     /* Ieyasu: protect the gate! */
    MSG_GUARD_1 = 214,     /* Tadakatu begins to guard it */
    MSG_GUARD_2 = 215,     /* Tadakatu waits at the gate ahead */
    MSG_EVT_00 = 218,      /* no text */
    MSG_NEAR = 220,        /* Tadakatu comes nearer */
    MSG_TALK_0 = 221,      /* the soldiers of both sides talk about him: 221, 222 and 250 to 259 */
    MSG_TALK_1 = 222,
    MSG_TALK_2 = 250
};

cEmGroupInfo::EM_INFO *m_pTadakatu;

cEv006_EVT_00::cEv006_EVT_00()
{
}

void cEv006_EVT_00::Event_Init()
{
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_EVT_00, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
}

void cEv006_EVT_00::Event_End()
{
}

cEv006_TADAKATU_MOVE_0C::cEv006_TADAKATU_MOVE_0C()
{
}

void cEv006_TADAKATU_MOVE_0C::Event_End()
{
    cEmGroupInfo::EM_GROUP_INFO *group = pEmGroupInfo->getEmGroupInfo_Unique_em_id(EM_TADAKATU);

    if ((m_pTadakatu->em->emBaseFlg & EMBASEFLG_CLIP) && group->state == cEmGroupInfo::GROUP_ACT) {
        VEC camera;

        group->pos[0] = 2268.0f;
        group->pos[2] = 1224.0f;
        group->pos[3] = 1.0f;
        group->pos[1] = GetPosY(group->pos, ATARI_GROUND) + 300.0f;
        copyVec(camera, CamWork.get_pos());
        group->angle = Muki_plus_y(group->pos, camera, 0.0f, PI);
        copyVec(group->info[0].em->pos, group->pos);
        group->info[0].em->ang[1] = group->angle;
        group->info[0].em->PartsInit();
    } else {
        VEC pos = { 2389.0f, 438.18f, 1081.92f, 1.0f };

        pos[1] = GetPosY(pos, ATARI_GROUND);
        pEmGroupInfo->Unit_warp_Unit(UNIT_TADAKATU, pos);
    }
    Scenario->revive_Chara_range(r006::FLAG_TADAKATU_MOVE_0D, 0);
}

cEv006_TADAKATU_MOVE_0D::cEv006_TADAKATU_MOVE_0D()
{
}

void cEv006_TADAKATU_MOVE_0D::Event_End()
{
    cEmGroupInfo::EM_GROUP_INFO *group = pEmGroupInfo->getEmGroupInfo_Unique_em_id(EM_TADAKATU);

    if ((m_pTadakatu->em->emBaseFlg & EMBASEFLG_CLIP) && group->state == cEmGroupInfo::GROUP_ACT) {
        VEC camera;

        group->pos[0] = 3102.0f;
        group->pos[2] = 1836.0f;
        group->pos[3] = 1.0f;
        group->pos[1] = GetPosY(group->pos, ATARI_GROUND) + 300.0f;
        copyVec(camera, CamWork.get_pos());
        group->angle = Muki_plus_y(group->pos, camera, 0.0f, PI);
        copyVec(group->info[0].em->pos, group->pos);
        group->info[0].em->ang[1] = group->angle;
        group->info[0].em->PartsInit();
    } else {
        VEC pos = { 3277.0f, 525.0f, 1753.0f, 1.0f };

        pos[1] = GetPosY(pos, ATARI_GROUND);
        pEmGroupInfo->Unit_warp_Unit(UNIT_TADAKATU, pos);
    }
    Scenario->revive_Chara_range(r006::FLAG_TADAKATU_MOVE_0C, 0);
}

cEv006_EVT_01::cEv006_EVT_01()
{
}

cEv006_IEYASU::cEv006_IEYASU()
{
}

void cEv006_IEYASU::Event_Init()
{
    Scenario->change_StageBGM(41, 90, 180, 1);
    pEmGroupInfo->setAtkTblNo(EM_TADAKATU, 1);
}

cEv006_IEYASU_DIE::cEv006_IEYASU_DIE()
{
}

void cEv006_IEYASU_DIE::Event_Init()
{
    Flg_on(Sys.roomFlag, r006::FLAG_WIN);
}

cEv006_TADAKATU_DIE::cEv006_TADAKATU_DIE()
{
}

void cEv006_TADAKATU_DIE::Event_End()
{
    Flg_off(Sys.roomFlag, r006::FLAG_TADAKATU_RAGE);
}

cEv006_WIN::cEv006_WIN()
{
}

void cEv006_WIN::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

cEv006_GT_OP_00::cEv006_GT_OP_00()
{
}

void cEv006_GT_OP_00::Event_End()
{
    pScrSetWork->mdl[r006::MDL_GATE_0]->Forced_Hide_On();
    pScrSetWork->mdl[r006::MDL_GATE_0_OPEN]->Forced_Hide_Off();
    pEmGroupInfo->unitDispSet(UNIT_VICTIM_0, 0);
    pEmGroupInfo->unitDispSet(UNIT_VICTIM_1, 0);
    VEC pos = { 5593.42f, 625.84f, 1269.73f, 1.0f };
    pos[1] = GetPosY(pos, ATARI_GROUND);
    pEmGroupInfo->Unit_warp_Unit(UNIT_TADAKATU, pos);
    pEmGroupInfo->setNaviMapEffect(UNIT_TADAKATU, cEmGroupInfo::NAVI_EFFECT_BLINK);
    pEmGroupInfo->unitDispSet(UNIT_TADAKATU, 1);
    pEmGroupInfo->unitDispSet(0, 1);
    pEmGroupInfo->unitDispSet(11, 1);
    pEmGroupInfo->unitDispSet(1, 1);
    pEmGroupInfo->unitDispSet(21, 1);
    pEmGroupInfo->unitDispSet(2, 1);
    pEmGroupInfo->unitDispSet(20, 1);
    pEmGroupInfo->unitDispSet(14, 1);
    pEmGroupInfo->unitDispSet(22, 1);
    pEmGroupInfo->unitDispSet(6, 1);
    pEmGroupInfo->unitDispSet(7, 1);
    pEmGroupInfo->unitDispSet(4, 1);
    EmCtrl.emDrawMax = 16;
    Flg_on(Sys.roomFlag, r006::FLAG_TADAKATU_RAGE);
}

void cEv006_GT_OP_00::Event_FinalEnd()
{
    Scenario->setMissionPanel(4, 0);
    Flg_on(Sys.roomFlag, r006::FLAG_GATE_0_MSG);
}

cEv006_GT_OP_01::cEv006_GT_OP_01()
{
}

void cEv006_GT_OP_01::Event_End()
{
}

cEv006_GT_OP_02::cEv006_GT_OP_02()
{
}

void cEv006_GT_OP_02::Event_End()
{
    pScrSetWork->mdl[r006::MDL_GATE_2]->Forced_Hide_On();
    pScrSetWork->mdl[r006::MDL_GATE_2_OPEN]->Forced_Hide_Off();
    pEmGroupInfo->unitDispSet(23, 1);
    pEmGroupInfo->unitDispSet(24, 1);
    pEmGroupInfo->unitDispSet(5, 1);
    Scenario->call_GateOpMsg(2);
    Flg_off(Sys.roomFlag, r006::FLAG_TADAKATU_RAGE);
    if (!Flg_ck(Sys.roomFlag, r006::FLAG_GATE_3_OPEN)) {
        Flg_on(Sys.roomFlag, r006::FLAG_ENGUN);
        Scenario->call_EngunToutyaku();
    }
    Flg_on(Sys.roomFlag, r006::FLAG_GATE_2_OPEN);
}

void cEv006_GT_OP_02::Event_FinalEnd()
{
    if (!Flg_ck(Sys.roomFlag, r006::FLAG_TADAKATU_DEAD) && !Flg_ck(Sys.roomFlag, r006::FLAG_GATE_3_OPEN)) {
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_GUARD_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        Flg_on(Sys.roomFlag, r006::FLAG_TADAKATU_APPEAR);
    } else {
        pEmGroupInfo->Set_MaviWall(r006::WALL_GATE_2, 0, true);
    }
}

cEv006_GT_OP_03::cEv006_GT_OP_03()
{
}

void cEv006_GT_OP_03::Event_End()
{
    pScrSetWork->mdl[r006::MDL_GATE_3]->Forced_Hide_On();
    pScrSetWork->mdl[r006::MDL_GATE_3_OPEN]->Forced_Hide_Off();
    pEmGroupInfo->unitDispSet(23, 1);
    pEmGroupInfo->unitDispSet(24, 1);
    pEmGroupInfo->unitDispSet(5, 1);
    Scenario->call_GateOpMsg(3);
    Flg_off(Sys.roomFlag, r006::FLAG_TADAKATU_RAGE);
    if (!Flg_ck(Sys.roomFlag, r006::FLAG_GATE_2_OPEN)) {
        Flg_on(Sys.roomFlag, r006::FLAG_ENGUN);
        Scenario->call_EngunToutyaku();
    }
    Flg_on(Sys.roomFlag, r006::FLAG_GATE_3_OPEN);
}

void cEv006_GT_OP_03::Event_FinalEnd()
{
    if (!Flg_ck(Sys.roomFlag, r006::FLAG_TADAKATU_DEAD) && !Flg_ck(Sys.roomFlag, r006::FLAG_GATE_2_OPEN)) {
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_GUARD_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        Flg_on(Sys.roomFlag, r006::FLAG_TADAKATU_APPEAR);
    } else {
        pEmGroupInfo->Set_MaviWall(r006::WALL_GATE_3, 0, true);
    }
}

cEv006_GT_OP_04::cEv006_GT_OP_04()
{
}

void cEv006_GT_OP_04::Event_End()
{
    pScrSetWork->mdl[r006::MDL_GATE_4]->Forced_Hide_On();
    pScrSetWork->mdl[r006::MDL_GATE_4_OPEN]->Forced_Hide_Off();
    Scenario->call_GateOpMsg(4);
    pEmGroupInfo->unitDispSet(UNIT_IEYASU, 1);
    pEmGroupInfo->Event_RootCancel_Unit(UNIT_TADAKATU);
    VEC pos = { 1090.0f, 117.39f, 1279.4f, 1.0f };
    pos[1] = GetPosY(pos, ATARI_GROUND);
    pEmGroupInfo->Unit_warp_Unit(UNIT_TADAKATU, pos);
    Scenario->revive_Chara_range(r006::FLAG_TADAKATU02, 0);
}

void cEv006_GT_OP_04::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r006::WALL_GATE_4, 0, true);
}

cEv006_TADAKATU02::cEv006_TADAKATU02()
{
}

void cEv006_TADAKATU02::Event_End()
{
    VEC pos = { 1121.0f, 650.0f, 1986.0f, 1.0f };

    pos[1] = GetPosY(pos, ATARI_GROUND);
    pEmGroupInfo->Unit_warp_Unit(UNIT_TADAKATU, pos);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_TADAKATU, 1, cEmGroupInfo::ROOT_LOOP, 1.5f);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_GUARD_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_GUARD_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
}

void cEv006_TADAKATU02::Event_FinalEnd()
{
    if (Flg_ck(Sys.roomFlag, r006::FLAG_GATE_2_OPEN)) {
        pEmGroupInfo->Set_MaviWall(r006::WALL_GATE_2, 0, true);
    } else if (Flg_ck(Sys.roomFlag, r006::FLAG_GATE_3_OPEN)) {
        pEmGroupInfo->Set_MaviWall(r006::WALL_GATE_3, 0, true);
    } else {
        pEmGroupInfo->Set_MaviWall(r006::WALL_GATE_2, 0, false);
        pEmGroupInfo->Set_MaviWall(r006::WALL_GATE_3, 0, false);
    }
}

r006::r006()
{
}

r006::~r006()
{
}

/* The defeat of a captain opens each gate. When the player comes near the captain of gate 2 or 3, Tadakatu is moved
   there. */
void r006::r_Initialize()
{
    set_All_Event_Num(15);
    set_Event(FLAG_GATE_OPEN0, &evGateOpen0, 2096, 2355, NULL);
    set_Event(FLAG_GATE_OPEN2, &evGateOpen2, 2206, 2303, NULL);
    set_Event(FLAG_GATE_OPEN3, &evGateOpen3, 2208, 2304, NULL);
    set_Event(FLAG_GATE_OPEN4, &evGateOpen4, 2210, 2305, NULL);
    set_Event(FLAG_EVT00, &evEvt00, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_TADAKATU02, &evTadakatu02, 2098, 2356, NULL);
    set_Event(FLAG_TADAKATU_MOVE_0C, &evTadakatuMove0C, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_TADAKATU_MOVE_0D, &evTadakatuMove0D, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_IEYASU, &evIeyasu, 2100, 2357, NULL);
    set_Event(FLAG_IEYASU_DIE, &evIeyasuDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_TADAKATU_DIE, &evTadakatuDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_WIN, &evWin, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_IEYASU_DIE, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_WIN, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_TADAKATU_DIE, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY deadOrAlive[6] = {
        { EM_GATE_0, FLAG_GATE_OPEN0, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GATE_2, FLAG_GATE_OPEN2, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GATE_3, FLAG_GATE_OPEN3, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GATE_4, FLAG_GATE_OPEN4, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_TADAKATU, FLAG_TADAKATU_DIE, CHR_CHECK_ON },
        { EM_IEYASU, FLAG_IEYASU_DIE, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(6, deadOrAlive);

    HOESETONLY hitObj[1] = { { FLAG_EVT00, 15, HIT_OBJ_NORMAL } };
    set_Hit_Obj_Event(1, hitObj);

    CHRCHCKSETONLY charaRange[6] = {
        { EM_TADAKATU, FLAG_TADAKATU02, 0 },
        { EM_GATE_0, FLAG_EVT00, CHR_CHECK_ON },
        { EM_GATE_2, FLAG_TADAKATU_MOVE_0C, CHR_CHECK_ON },
        { EM_GATE_3, FLAG_TADAKATU_MOVE_0D, CHR_CHECK_ON },
        { EM_IEYASU, FLAG_IEYASU, CHR_CHECK_ON }
    };
    set_Chara_range(6, charaRange);

    door_init();
    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_START_1, UNIT_IEYASU);
    rageTime = 0;
    talkWait = 600;
    talkNo = 0;
    talkCount = 0;
    m_pTadakatu = pEmGroupInfo->getEmGroup_Unique_em_id(EM_TADAKATU);
}

void r006::StartEvt_Init()
{
}

void r006::StartEvt_End()
{
    pEmGroupInfo->unitDispSet(0, 0);
    pEmGroupInfo->unitDispSet(11, 0);
    pEmGroupInfo->unitDispSet(1, 0);
    pEmGroupInfo->unitDispSet(21, 0);
    pEmGroupInfo->unitDispSet(2, 0);
    pEmGroupInfo->unitDispSet(20, 0);
    pEmGroupInfo->unitDispSet(14, 0);
    pEmGroupInfo->unitDispSet(22, 0);
    pEmGroupInfo->unitDispSet(6, 0);
    pEmGroupInfo->unitDispSet(7, 0);
    pEmGroupInfo->unitDispSet(4, 0);
    pEmGroupInfo->unitDispSet(23, 0);
    pEmGroupInfo->unitDispSet(24, 0);
    pEmGroupInfo->unitDispSet(5, 0);
    pEmGroupInfo->unitDispSet(UNIT_IEYASU, 0);
}

void r006::r_Release()
{
}

/* The messages about Tadakatu, above all while he hunts the player; the reinforcements; the messages of the first gate. */
void r006::r_Move()
{
    if (m_pTadakatu->em->emflg & EMFLG_DIE_EVENT)
        Flg_on(Sys.roomFlag, FLAG_TADAKATU_DEAD);
    if (Flg_ck(Sys.roomFlag, FLAG_TADAKATU_DEAD)) {
        revive_Chara_range(FLAG_TADAKATU02, 0);
        revive_Chara_range(7, 0); /* there is no such event */
        revive_Chara_range(FLAG_TADAKATU_MOVE_0C, 0);
        revive_Chara_range(FLAG_TADAKATU_MOVE_0D, 0);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_TADAKATU_RAGE)) {
        rageTime++;
        /* every half minute */
        if (rageTime % 1800 == 0)
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_RAGE + GameRnd() % 5, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        /* twelve messages one after the other, 15 seconds apart, and all of them twice */
        if (talkWait > 0)
            talkWait--;
        if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(cCockpit::MSG_NONE) && talkWait == 0 && talkCount < 2) {
            switch (talkNo) {
            case 0:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 1:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 2:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 3:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_2 + 1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 4:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_2 + 2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 5:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_2 + 3, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 6:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_2 + 4, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 7:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_2 + 5, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 8:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_2 + 6, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 9:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_2 + 7, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 10:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_2 + 8, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo++;
                break;
            case 11:
                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TALK_2 + 9, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                talkNo = 0;
                talkCount++;
                break;
            }
            talkWait = 900;
        }
        if (rageTime % 900 == 0)
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_NEAR, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_TADAKATU_DEAD) && Flg_ck(Sys.roomFlag, FLAG_TADAKATU_APPEAR)) {
        Flg_on(Sys.roomFlag, FLAG_TADAKATU02);
        Flg_off(Sys.roomFlag, FLAG_TADAKATU_APPEAR);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ENGUN)) {
        if (MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
            pEmGroupInfo->unitDispSet(UNIT_ENGUN, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN, 1, 1);
            /* each of the other four comes with a chance of 200 in 256 */
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(UNIT_ENGUN + 1, 1);
                pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 1, 1, 1);
            }
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(UNIT_ENGUN + 2, 1);
                pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 2, 1, 1);
            }
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(UNIT_ENGUN + 3, 1);
                pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 3, 1, 1);
            }
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(UNIT_ENGUN + 4, 1);
                pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 4, 1, 1);
            }
            Flg_off(Sys.roomFlag, FLAG_ENGUN);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_GATE_0_MSG) && !isMissionPanelMode()) {
        Scenario->call_GateOpMsg(0);
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_GATE_0_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_GATE_0_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_GATE_0_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_GATE_0_3, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_GATE_0_LAST, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        Flg_on(Sys.roomFlag, FLAG_GATE_0_MSG_END);
        pEmGroupInfo->Set_MaviWall(WALL_GATE_0, 0, true);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_TADAKATU, 1, 1);
        Flg_off(Sys.roomFlag, FLAG_GATE_0_MSG);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_GATE_0_MSG_END)) {
        if (MSG_BEGUN(MSG_GATE_0_LAST)) {
            pEmGroupInfo->unitNaviMapDispSet(UNIT_VICTIM_0, 0, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_VICTIM_1, 0, 1);
            Flg_off(Sys.roomFlag, FLAG_GATE_0_MSG_END);
        }
    }
}

void r006::door_init()
{
    pScrSetWork->mdl[MDL_GATE_0]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_GATE_0_OPEN]->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(WALL_GATE_0, 1, false);
    pScrSetWork->mdl[MDL_GATE_2]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_GATE_2_OPEN]->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(WALL_GATE_2, 1, false);
    pScrSetWork->mdl[MDL_GATE_3]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_GATE_3_OPEN]->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(WALL_GATE_3, 1, false);
    pScrSetWork->mdl[MDL_GATE_4]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_GATE_4_OPEN]->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(WALL_GATE_4, 1, false);
}

void r006::Clear_End()
{
    cEmGroupInfo::EM_GROUP_INFO *group = pEmGroupInfo->getEmGroupInfo_Unique_em_id(EM_TADAKATU);

    if (group->info[0].flag & cEmGroupInfo::EM_INFO_DEAD)
        set_SpecialMission(1);
}
