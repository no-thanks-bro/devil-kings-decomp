#include "r00c.h"
#include "cEffSys.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cPl.h"
#include "cScrSet.h"
#include "cSndSE.h"
#include "cVoice.h"
#include "global.h"
#include "main.h"
#include "sub.h"

/* The units that the events move. */
enum
{
    UNIT_IMAGAWA = 9,
    UNIT_ATTACK_0 = 10,
    UNIT_ATTACK_1 = 11
};

/* What is heard one after the other during a panic; the last entry is the end. */
u32 r00c::m_buzzVoiceTbl[] = { 161, 162, 163, 0xffffffff };

void cEv00C_OPEN_GATE1::Event_End()
{
    pScrSetWork->mdl[r00c::MDL_GATE1_OPEN]->Forced_Hide_Off();
    pScrSetWork->mdl[r00c::MDL_GATE1]->Forced_Hide_On();
    Scenario->call_GateOpMsg(0);
}

void cEv00C_OPEN_GATE1::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(7, 0, true);
}

void cEv00C_OPEN_GATE2::Event_End()
{
    pScrSetWork->mdl[r00c::MDL_GATE2_OPEN]->Forced_Hide_Off();
    pScrSetWork->mdl[r00c::MDL_GATE2]->Forced_Hide_On();
    Scenario->call_GateOpMsg(1);
}

void cEv00C_OPEN_GATE2::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(8, 0, true);
}

void cEv00C_OPEN_GATE4::Event_End()
{
    pScrSetWork->mdl[r00c::MDL_GATE4_OPEN]->Forced_Hide_Off();
    pScrSetWork->mdl[r00c::MDL_GATE4]->Forced_Hide_On();
    Scenario->call_GateOpMsg(3);
    Flg_on(Sys.roomFlag, r00c::FLAG_GATE4);
    Scenario->Cancel_TimeEvent(r00c::FLAG_PANIC_START);
    Scenario->Cancel_TimeEvent(r00c::FLAG_PANIC_END);
}

void cEv00C_OPEN_GATE4::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(9, 0, true);
}

void cEv00C_IMAGAWA_APPEAR::Event_Init()
{
    Scenario->change_StageBGM(42, 60, 100, 1);
    Flg_on(Sys.roomFlag, r00c::FLAG_IMAGAWA);
}

void cEv00C_IMAGAWA_APPEAR::Event_FinalEnd()
{
    pEmGroupInfo->setNaviMapEffect(UNIT_IMAGAWA, cEmGroupInfo::NAVI_EFFECT_SHORT);
}

void cEv00C_IMAGAWA_DIE::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

void cEv00C_START_ATTACK::Event_End()
{
    pEmGroupInfo->Event_RootStart_Unit(UNIT_ATTACK_0, 1, 0, ROOT_SPEED_DEFAULT);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_ATTACK_1, 2, 0, ROOT_SPEED_DEFAULT);
    pEmGroupInfo->setNaviMapEffect(UNIT_ATTACK_0, cEmGroupInfo::NAVI_EFFECT_SHORT);
    pEmGroupInfo->setNaviMapEffect(UNIT_ATTACK_1, cEmGroupInfo::NAVI_EFFECT_SHORT);
    Scenario->call_Msg(201, 0);
    Scenario->call_Msg(202, 0);
    Flg_on(Sys.roomFlag, r00c::FLAG_ATTACK);
}

r00c::r00c()
{
}

r00c::~r00c()
{
}

void r00c::r_Initialize()
{
    panicMove = &r00c::switchPanicReady;
    thunderMove = &r00c::thunderMoveEffect;
    buzzVoiceNo = 0;
    set_All_Event_Num(6);
    set_Event(FLAG_OPEN_GATE1, &evOpenGate1, 2232, 2318, NULL);
    set_Event(FLAG_OPEN_GATE2, &evOpenGate2, 2234, 2319, NULL);
    set_Event(FLAG_OPEN_GATE4, &evOpenGate4, 2236, 2320, NULL);
    set_Event(FLAG_IMAGAWA_APPEAR, &evImagawaAppear, 2142, 2376, NULL);
    set_Event(FLAG_IMAGAWA_DIE, &evImagawaDie, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_EVT_START_ATTACK, &evStartAttack, 0xffffffff, 0xffffffff, NULL);
    set_Evt_Spflag(FLAG_IMAGAWA_DIE, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY deadOrAlive[4] = {
        { 82, FLAG_OPEN_GATE1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 201, FLAG_OPEN_GATE2, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 217, FLAG_OPEN_GATE4, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 254, FLAG_IMAGAWA_DIE, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(4, deadOrAlive);

    u8 hideMdl[] = { MDL_GATE1_OPEN, 7, MDL_GATE2_OPEN, 8, MDL_GATE4_OPEN, 9, 0xff };
    for (u8 i = 0; hideMdl[i] != 0xff; i++) {
        cScrSetMdl *mdl = pScrSetWork->mdl[hideMdl[i]];
        mdl->Forced_Hide_On();
    }
    pEmGroupInfo->Set_MaviWall(7, 1, false);
    pEmGroupInfo->Set_MaviWall(8, 1, false);
    pEmGroupInfo->Set_MaviWall(9, 1, false);

    CHRCHCKSETONLY charaRange[1] = { { 254, FLAG_IMAGAWA_APPEAR, CHR_CHECK_ON } };
    set_Chara_range(1, charaRange);

    ROOTMOVEONLY rootMove[2] = { { UNIT_ATTACK_0, 1, 0 }, { UNIT_ATTACK_1, 2, 0 } };
    set_Root_Move(2, rootMove);

    GENESETONLY gene[1] = { { 326, 1 } };
    set_Generater(1, gene);

    effect_sys.par_set(125, 0, 0);
    VEC pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    effect_sys.emi_set(579, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
    rainFrame = 0;
    Flg_on(Sys.roomFlag, FLAG_CALM);
    Set_TimeEvent(FLAG_THUNDER, 300);
    thunderNo = 0;
}

void r00c::r_Release()
{
}

void r00c::StartEvt_End()
{
    call_Msg(200, 0);
    Flg_on(Sys.roomFlag, FLAG_START_MSG);
}

void r00c::r_Move()
{
    if (!Flg_ck(Sys.roomFlag, FLAG_ATTACK)) {
        if (Flg_ck(Sys.roomFlag, FLAG_START_MSG)) {
            if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(200))
                Flg_on(Sys.roomFlag, FLAG_EVT_START_ATTACK);
        }
    } else if (!Flg_ck(Sys.roomFlag, FLAG_PANIC_FIRST)) {
        if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(202))
            Flg_on(Sys.roomFlag, FLAG_PANIC_START);
    } else if (Flg_ck(Sys.roomFlag, FLAG_MIKATA_MSG)) {
        if (Game.get_pRoom()->get_pCockpit()->isMsgPlay(206)) {
            Flg_off(Sys.roomFlag, FLAG_MIKATA_MSG);
            pEmGroupInfo->setNaviMapEffect(UNIT_IMAGAWA, cEmGroupInfo::NAVI_EFFECT_SHORT);
        }
    } else if (!Flg_ck(Sys.roomFlag, FLAG_PANIC_LAST) && Flg_ck(Sys.roomFlag, FLAG_GATE4)) {
        Flg_on(Sys.roomFlag, FLAG_PANIC_END);
        Flg_off(Sys.roomFlag, FLAG_PANIC_START);
        panicMove = &r00c::switchPanicReady;
    }
    if (!Flg_ck(Sys.roomFlag, ROOM_FLAG_CLEAR_EVT) && !Flg_ck(Sys.roomFlag, ROOM_FLAG_DEAD_EVT)) {
        if (panicMove)
            (this->*panicMove)();
        if (Flg_ck(Sys.roomFlag, FLAG_PANIC_CHANGE)) {
            if (Flg_ck(Sys.roomFlag, FLAG_PANIC)) {
                pEmGroupInfo->setKyoukouAll(0, 1800);
                Set_TimeEvent(FLAG_PANIC_CHANGE, 60);
            }
            Flg_off(Sys.roomFlag, FLAG_PANIC_CHANGE);
        }
        if (Flg_ck(Sys.roomFlag, FLAG_BUZZ_VOICE)) {
            if (m_buzzVoiceTbl[buzzVoiceNo] != 0xffffffff) {
                Voice.playVoice(24, m_buzzVoiceTbl[buzzVoiceNo], 1, 100);
                buzzVoiceNo++;
            } else {
                buzzVoiceNo = 0;
            }
            Set_TimeEvent(FLAG_BUZZ_VOICE, 480);
            Flg_off(Sys.roomFlag, FLAG_BUZZ_VOICE);
        }
        if (thunderMove)
            (this->*thunderMove)();
    }
}

void r00c::r_NotStopPause_Move()
{
    u32 frame = Sys.vsyncCount % 82;

    if (!Flg_ck(Sys.roomFlag, ROOM_FLAG_END) && rainFrame >= frame) {
        if (Flg_ck(Sys.roomFlag, FLAG_PANIC) || Flg_ck(Sys.roomFlag, FLAG_CALM)) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), 1, 0);
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), 2, 0);
        } else {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), 41, 0);
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), 42, 0);
        }
    }
    rainFrame = frame;
}

void r00c::switchPanicReady()
{
    if (Flg_ck(Sys.roomFlag, FLAG_PANIC_START) || Flg_ck(Sys.roomFlag, FLAG_PANIC_END)) {
        panicMove = &r00c::switchPanicMsg;
        if (Flg_ck(Sys.roomFlag, FLAG_GATE4))
            Flg_on(Sys.roomFlag, FLAG_PANIC_LAST);
    }
}

void r00c::switchPanicMsg()
{
    if (Flg_ck(Sys.roomFlag, FLAG_PANIC_START)) {
        if (!Flg_ck(Sys.roomFlag, FLAG_PANIC_FIRST)) {
            panicMsg[0] = 203;
            panicMsg[1] = 211;
            panicMsg[2] = 205;
            Flg_on(Sys.roomFlag, FLAG_KEEP_BGM);
        } else {
            panicMsg[0] = 210;
            panicMsg[1] = 211;
            panicMsg[2] = 212;
        }
    } else {
        if (!Flg_ck(Sys.roomFlag, FLAG_GATE4)) {
            panicMsg[0] = 207;
            panicMsg[1] = 208;
            panicMsg[2] = 209;
        } else {
            panicMsg[0] = 213;
            panicMsg[1] = 214;
            panicMsg[2] = 209;
            if (!Flg_ck(Sys.roomFlag, FLAG_PANIC))
                Flg_on(Sys.roomFlag, FLAG_KEEP_BGM);
        }
    }
    call_Msg(panicMsg[0], 0);
    call_Msg(panicMsg[1], 0);
    if (!Flg_ck(Sys.roomFlag, FLAG_GATE4))
        call_Msg(panicMsg[2], 0);
    if (!Flg_ck(Sys.roomFlag, FLAG_PANIC_FIRST)) {
        Flg_on(Sys.roomFlag, FLAG_PANIC_FIRST);
        call_Msg(206, 0);
        Flg_on(Sys.roomFlag, FLAG_MIKATA_MSG);
    }
    panicMove = &r00c::switchPanicStatus;
}

void r00c::switchPanicStatus()
{
    if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(panicMsg[0])) {
        if (Flg_ck(Sys.roomFlag, FLAG_PANIC_START)) {
            Flg_on(Sys.roomFlag, FLAG_PANIC);
            Flg_on(Sys.roomFlag, FLAG_PANIC_CHANGE);
            Flg_off(Sys.roomFlag, FLAG_PANIC_START);
            Flg_off(Sys.roomFlag, FLAG_CALM);
            Set_TimeEvent(FLAG_PANIC_END, 1800);
            Set_TimeEvent(FLAG_BUZZ_VOICE, 480);
        } else {
            pEmGroupInfo->endKyoukouAll(0);
            Flg_off(Sys.roomFlag, FLAG_PANIC);
            Flg_off(Sys.roomFlag, FLAG_PANIC_END);
            Flg_off(Sys.roomFlag, FLAG_PANIC_CHANGE);
            Cancel_TimeEvent(FLAG_PANIC_CHANGE);
            Cancel_TimeEvent(FLAG_BUZZ_VOICE);
            if (!Flg_ck(Sys.roomFlag, FLAG_GATE4))
                Set_TimeEvent(FLAG_PANIC_START, 1800);
        }
        if (Flg_ck(Sys.roomFlag, FLAG_KEEP_BGM)) {
            Set_TimeEvent(FLAG_PANIC_SE, 60);
            panicMove = &r00c::switchPanicSE;
            Flg_off(Sys.roomFlag, FLAG_KEEP_BGM);
        } else {
            panicMove = &r00c::switchPanicBgm;
        }
    }
}

void r00c::switchPanicBgm()
{
    if (Game.get_pRoom()->get_pCockpit()->isMsgPlay(panicMsg[1])) {
        if (!Flg_ck(Sys.roomFlag, FLAG_IMAGAWA)) {
            if (Flg_ck(Sys.roomFlag, FLAG_PANIC))
                change_StageBGM(23, 150, 30, 1);
            else
                change_StageBGM(30, 90, 140, 1);
        }
        Set_TimeEvent(FLAG_PANIC_SE, 60);
        panicMove = &r00c::switchPanicSE;
    }
}

void r00c::switchPanicSE()
{
    if (Flg_ck(Sys.roomFlag, FLAG_PANIC_SE)) {
        Flg_off(Sys.roomFlag, FLAG_PANIC_SE);
        if (Flg_ck(Sys.roomFlag, FLAG_PANIC))
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), 8, pPl->getWMat2()[3], 0, 0, 0, 0);
        else
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), 6, pPl->getWMat2()[3], 0, 0, 0, 0);
        panicMove = &r00c::switchPanicReady;
    }
}

void r00c::thunderMoveEffect()
{
    static u32 flashTbl[2] = { 1067, 1133 };

    if (!(pPl->plStatus & PL_STATUS_SP_COMBO)) {
        if (Flg_ck(Sys.roomFlag, FLAG_THUNDER)) {
            if (!Game.get_pRoom()->get_pCockpit()->isMsgPlay(panicMsg[1])) {
                VEC pos;
                copyVec(pos, pPl->getWMat2()[3]);
                pos[1] += 20.0f;
                effect_sys.emi_set(flashTbl[thunderNo], pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                Flg_off(Sys.roomFlag, FLAG_THUNDER);
                thunderNo ^= 1;
                Set_TimeEvent(FLAG_THUNDER, 300);
                Set_TimeEvent(FLAG_THUNDER_SE, 1);
                thunderMove = &r00c::thunderMoveSE;
            }
        }
    }
}

void r00c::thunderMoveSE()
{
    static u32 panicSeTbl[3] = { 3, 4, 5 };
    static u32 seTbl[3] = { 43, 44, 45 };

    if (Flg_ck(Sys.roomFlag, FLAG_THUNDER_SE)) {
        u8 no = (u8)(GameRand_set_sp0_1() * 3.0f);
        VEC offset = { 0.0f, 0.0f, 0.0f, 0.0f };
        offset[2] = GameRand_set_sp0_1() * 20.0f + 20.0f;
        rotVector(offset, offset, GameRand_set_sp1_1() * 3.1415927f);
        sceVu0AddVector(thunderPos, pPl->getWMat2()[3], offset);
        u8 no2 = (u8)(GameRand_set_sp0_1() * 2.0f);
        if (Flg_ck(Sys.roomFlag, FLAG_PANIC) || Flg_ck(Sys.roomFlag, FLAG_CALM)) {
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), panicSeTbl[no], thunderPos, 0, 0, 0, 0);
            thunderSeNo = no2 >= no ? panicSeTbl[no2 + 1] : panicSeTbl[no2];
        } else {
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), seTbl[no], thunderPos, 0, 0, 0, 0);
            thunderSeNo = no2 >= no ? seTbl[no2 + 1] : seTbl[no2];
        }
        Flg_off(Sys.roomFlag, FLAG_THUNDER_SE);
        Set_TimeEvent(FLAG_THUNDER_SE, 30);
        thunderMove = &r00c::thunderMoveSE2;
    }
}

void r00c::thunderMoveSE2()
{
    if (Flg_ck(Sys.roomFlag, FLAG_THUNDER_SE)) {
        SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), thunderSeNo, thunderPos, 0, 0, 0, 0);
        Flg_off(Sys.roomFlag, FLAG_THUNDER_SE);
        thunderMove = &r00c::thunderMoveEffect;
    }
}
