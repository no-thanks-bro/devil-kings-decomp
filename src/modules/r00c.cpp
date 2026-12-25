/* The surprise attack on Imagawa's army in a thunderstorm. Again and again his men fall into a panic for half a minute. */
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
    UNIT_ATTACK_0 = 10, /* the surprise attack at the start */
    UNIT_ATTACK_1 = 11
};

/* The officers with an event of their own */
enum
{
    EM_GATE_1 = 82,
    EM_GATE_2 = 201,
    EM_GATE_4 = 217,
    EM_IMAGAWA = 254
};

/* The messages of the room. MSG_PANIC_...: a panic starts (_FIRST: the first one), it ends (_END), it ends for good (_LAST) */
enum
{
    MSG_START = 200,
    MSG_ATTACK_0 = 201,    /* a surprise attack on Imagawa's army */
    MSG_ATTACK_1 = 202,
    MSG_PANIC_FIRST_0 = 203,
    MSG_PANIC_FIRST_2 = 205,
    MSG_AIM = 206,         /* "Defeat Muri!", which is Imagawa */
    MSG_PANIC_END_0 = 207, /* Imagawa is ashamed of his screams */
    MSG_PANIC_END_1 = 208, /* the morale rises */
    MSG_PANIC_END_2 = 209,
    MSG_PANIC_0 = 210,     /* Imagawa: his men are slaughtered */
    MSG_PANIC_1 = 211,     /* the morale falls */
    MSG_PANIC_2 = 212,     /* Imagawa calls for help */
    MSG_PANIC_LAST_0 = 213,
    MSG_PANIC_LAST_1 = 214 /* the morale is back */
};

/* The sounds of the stage. The storm sounds different during a panic and before the first one. */
enum
{
    SE_PANIC_RAIN_0 = 1, /* both together */
    SE_PANIC_RAIN_1 = 2,
    SE_PANIC_THUNDER = 3, /* 3 to 5 */
    SE_PANIC_END = 6,
    SE_PANIC_START = 8,
    SE_RAIN_0 = 41,
    SE_RAIN_1 = 42,
    SE_THUNDER = 43 /* 43 to 45 */
};

/* The voices of the panic; those of r010 have the same number. */
enum
{
    VOICE_CHARA = 24
};

/* A panic lasts half a minute; the next one starts half a minute later. */
#define PANIC_TIME 1800

/* The voices that are heard one after the other during a panic; the last entry is the end. */
u32 r00c::m_buzzVoiceTbl[] = { 161, 162, 163, 0xffffffff };

void cEv00C_OPEN_GATE1::Event_End()
{
    pScrSetWork->mdl[r00c::MDL_GATE_1_OPEN]->Forced_Hide_Off();
    pScrSetWork->mdl[r00c::MDL_GATE_1]->Forced_Hide_On();
    Scenario->call_GateOpMsg(0);
}

void cEv00C_OPEN_GATE1::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00c::MDL_GATE_1_WALL, 0, true);
}

void cEv00C_OPEN_GATE2::Event_End()
{
    pScrSetWork->mdl[r00c::MDL_GATE_2_OPEN]->Forced_Hide_Off();
    pScrSetWork->mdl[r00c::MDL_GATE_2]->Forced_Hide_On();
    Scenario->call_GateOpMsg(1);
}

void cEv00C_OPEN_GATE2::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00c::MDL_GATE_2_WALL, 0, true);
}

void cEv00C_OPEN_GATE4::Event_End()
{
    pScrSetWork->mdl[r00c::MDL_GATE_4_OPEN]->Forced_Hide_Off();
    pScrSetWork->mdl[r00c::MDL_GATE_4]->Forced_Hide_On();
    Scenario->call_GateOpMsg(3);
    Flg_on(Sys.roomFlag, r00c::FLAG_GATE4);
    Scenario->Cancel_TimeEvent(r00c::FLAG_PANIC_START);
    Scenario->Cancel_TimeEvent(r00c::FLAG_PANIC_END);
}

void cEv00C_OPEN_GATE4::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00c::MDL_GATE_4_WALL, 0, true);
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
    Scenario->call_Msg(MSG_ATTACK_0, 0);
    Scenario->call_Msg(MSG_ATTACK_1, 0);
    Flg_on(Sys.roomFlag, r00c::FLAG_ATTACK);
}

r00c::r00c()
{
}

r00c::~r00c()
{
}

/* panicMove and thunderMove are the states of the panic and of the thunderstorm; r_Move() calls them. */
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
    set_Event(FLAG_IMAGAWA_DIE, &evImagawaDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_START_ATTACK, &evStartAttack, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_IMAGAWA_DIE, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY deadOrAlive[4] = {
        { EM_GATE_1, FLAG_OPEN_GATE1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GATE_2, FLAG_OPEN_GATE2, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GATE_4, FLAG_OPEN_GATE4, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_IMAGAWA, FLAG_IMAGAWA_DIE, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(4, deadOrAlive);

    u8 hideMdl[] = {
        MDL_GATE_1_OPEN, MDL_GATE_1_WALL, MDL_GATE_2_OPEN, MDL_GATE_2_WALL, MDL_GATE_4_OPEN, MDL_GATE_4_WALL, 0xff
    };
    for (u8 i = 0; hideMdl[i] != 0xff; i++) {
        cScrSetMdl *mdl = pScrSetWork->mdl[hideMdl[i]];
        mdl->Forced_Hide_On();
    }
    pEmGroupInfo->Set_MaviWall(MDL_GATE_1_WALL, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_2_WALL, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_4_WALL, 1, false);

    CHRCHCKSETONLY charaRange[1] = { { EM_IMAGAWA, FLAG_IMAGAWA_APPEAR, CHR_CHECK_ON } };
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
    call_Msg(MSG_START, 0);
    Flg_on(Sys.roomFlag, FLAG_START_MSG);
}

/* First the course of the battle: two units attack after the first message, the first panic follows their messages, and
   no more panics come once gate 4 is open. Then the current states of the panic and the thunderstorm. */
void r00c::r_Move()
{
    if (!Flg_ck(Sys.roomFlag, FLAG_ATTACK)) {
        if (Flg_ck(Sys.roomFlag, FLAG_START_MSG)) {
            if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_START))
                Flg_on(Sys.roomFlag, FLAG_EVT_START_ATTACK);
        }
    } else if (!Flg_ck(Sys.roomFlag, FLAG_PANIC_FIRST)) {
        if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ATTACK_1))
            Flg_on(Sys.roomFlag, FLAG_PANIC_START);
    } else if (Flg_ck(Sys.roomFlag, FLAG_AIM_MSG)) {
        if (Game.get_pRoom()->get_pCockpit()->isMsgPlay(MSG_AIM)) {
            Flg_off(Sys.roomFlag, FLAG_AIM_MSG);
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
        if (Flg_ck(Sys.roomFlag, FLAG_PANIC_RENEW)) {
            if (Flg_ck(Sys.roomFlag, FLAG_PANIC)) {
                pEmGroupInfo->setKyoukouAll(cEmGroupInfo::SIDE_ENEMY, PANIC_TIME);
                Set_TimeEvent(FLAG_PANIC_RENEW, 60);
            }
            Flg_off(Sys.roomFlag, FLAG_PANIC_RENEW);
        }
        if (Flg_ck(Sys.roomFlag, FLAG_BUZZ_VOICE)) {
            if (m_buzzVoiceTbl[buzzVoiceNo] != 0xffffffff) {
                Voice.playVoice(VOICE_CHARA, m_buzzVoiceTbl[buzzVoiceNo], cVoice::FLAG_WAIT, 100);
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
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_PANIC_RAIN_0, 0);
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_PANIC_RAIN_1, 0);
        } else {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_RAIN_0, 0);
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_RAIN_1, 0);
        }
    }
    rainFrame = frame;
}

/* The steps when a panic starts or ends: wait for it, the messages, the change itself, the music, the sound. */
void r00c::switchPanicReady()
{
    if (Flg_ck(Sys.roomFlag, FLAG_PANIC_START) || Flg_ck(Sys.roomFlag, FLAG_PANIC_END)) {
        panicMove = &r00c::switchPanicMsg;
        if (Flg_ck(Sys.roomFlag, FLAG_GATE4))
            Flg_on(Sys.roomFlag, FLAG_PANIC_LAST);
    }
}

/* The messages at the start and at the end of a panic; the first start and the last end have others. Then the panic
   itself starts or ends (switchPanicStatus). */
void r00c::switchPanicMsg()
{
    if (Flg_ck(Sys.roomFlag, FLAG_PANIC_START)) {
        if (!Flg_ck(Sys.roomFlag, FLAG_PANIC_FIRST)) {
            panicMsg[0] = MSG_PANIC_FIRST_0;
            panicMsg[1] = MSG_PANIC_1;
            panicMsg[2] = MSG_PANIC_FIRST_2;
            Flg_on(Sys.roomFlag, FLAG_KEEP_BGM);
        } else {
            panicMsg[0] = MSG_PANIC_0;
            panicMsg[1] = MSG_PANIC_1;
            panicMsg[2] = MSG_PANIC_2;
        }
    } else {
        if (!Flg_ck(Sys.roomFlag, FLAG_GATE4)) {
            panicMsg[0] = MSG_PANIC_END_0;
            panicMsg[1] = MSG_PANIC_END_1;
            panicMsg[2] = MSG_PANIC_END_2;
        } else {
            panicMsg[0] = MSG_PANIC_LAST_0;
            panicMsg[1] = MSG_PANIC_LAST_1;
            panicMsg[2] = MSG_PANIC_END_2;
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
        call_Msg(MSG_AIM, 0);
        Flg_on(Sys.roomFlag, FLAG_AIM_MSG);
    }
    panicMove = &r00c::switchPanicStatus;
}

void r00c::switchPanicStatus()
{
    if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(panicMsg[0])) {
        if (Flg_ck(Sys.roomFlag, FLAG_PANIC_START)) {
            Flg_on(Sys.roomFlag, FLAG_PANIC);
            Flg_on(Sys.roomFlag, FLAG_PANIC_RENEW);
            Flg_off(Sys.roomFlag, FLAG_PANIC_START);
            Flg_off(Sys.roomFlag, FLAG_CALM);
            Set_TimeEvent(FLAG_PANIC_END, PANIC_TIME);
            Set_TimeEvent(FLAG_BUZZ_VOICE, 480);
        } else {
            pEmGroupInfo->endKyoukouAll(cEmGroupInfo::SIDE_ENEMY);
            Flg_off(Sys.roomFlag, FLAG_PANIC);
            Flg_off(Sys.roomFlag, FLAG_PANIC_END);
            Flg_off(Sys.roomFlag, FLAG_PANIC_RENEW);
            Cancel_TimeEvent(FLAG_PANIC_RENEW);
            Cancel_TimeEvent(FLAG_BUZZ_VOICE);
            if (!Flg_ck(Sys.roomFlag, FLAG_GATE4))
                Set_TimeEvent(FLAG_PANIC_START, PANIC_TIME);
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
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_PANIC_START, pPl->getWMat2()[3], 0, 0, 0, 0);
        else
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_PANIC_END, pPl->getWMat2()[3], 0, 0, 0, 0);
        panicMove = &r00c::switchPanicReady;
    }
}

/* The thunder every five seconds: a flash near the player, one sound at once and a second one half a second later. */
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
    static u32 panicSeTbl[3] = { SE_PANIC_THUNDER, SE_PANIC_THUNDER + 1, SE_PANIC_THUNDER + 2 };
    static u32 seTbl[3] = { SE_THUNDER, SE_THUNDER + 1, SE_THUNDER + 2 };

    if (Flg_ck(Sys.roomFlag, FLAG_THUNDER_SE)) {
        u8 no = (u8)(GameRand_set_sp0_1() * 3.0f);
        VEC offset = { 0.0f, 0.0f, 0.0f, 0.0f };
        offset[2] = GameRand_set_sp0_1() * 20.0f + 20.0f;
        rotVector(offset, offset, GameRand_set_sp1_1() * PI);
        sceVu0AddVector(thunderPos, pPl->getWMat2()[3], offset);
        /* the second sound: one of the other two */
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
