/* The battle against Akechi in the burning castle. Only the part where the player is has its fires and models. */
#include "r00a.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScrSet.h"
#include "cScroll.h"
#include "cSndSE.h"
#include "global.h"

/* The units that the events move. */
enum
{
    /* they appear ten seconds after a captain is defeated */
    UNIT_DESTROY01 = 2, /* 2 to 4 */
    UNIT_DESTROY06 = 7, /* 7 and 8 */
    UNIT_AKECHI = 9, /* he is there from the start */
    UNIT_GUARD = 24 /* 24 to 27: they appear with Akechi */
};

/* The captains with an event of their own */
enum
{
    EM_GATE = 20,
    EM_DESTROY06 = 75,
    EM_AKECHI = 108
};

/* The messages of the room */
enum
{
    MSG_START_0 = 200,
    MSG_START_1 = 201, /* no English text */
    MSG_START_2 = 202, /* Akechi: what a feast of death */
    MSG_AIM = 203,     /* "Defeat Reaper!", which is Akechi */
    MSG_AKECHI_0 = 204,
    MSG_AKECHI_1 = 205,
    MSG_AKECHI_2 = 206 /* no English text */
};

/* The sounds of the room. */
enum
{
    SE_FIRE_FAR = 32,
    SE_FIRE_NEAR = 33,
    SE_FIRE_3D = 36
};

/* eff_del finds the effects by this number plus the number of their group. */
enum
{
    EFF_KIND_FIRE = 200
};

/* The fire that already burns in the cutscene at the start */
#define EFF_START_FIRE 0x288

/* An effect and its position. */
struct EFF_SET
{
    u32 no; /* 0x00: with EFF_NO_PAR a particle effect; 0 = end */
    VEC pos; /* 0x10 */
};

#define EFF_NO_PAR 0x80000000
#define EFF_NO_MASK 0x3fffffff
/* Frames until the sounds of the fires are played again. */
#define SE_INTERVAL 81

/* What burns in each part of the castle. A list ends with the number 0. */
static EFF_SET effSet0[1] = {
    { 0 },
};
static EFF_SET effSet1[4] = {
    { 0x28e },
    { EFF_START_FIRE, { 1944.0f, 0.0f, 1772.0f, 0.0f } },
    { EFF_NO_PAR | 0x111 },
    { 0 },
};
static EFF_SET effSet2[4] = {
    { 0x289, { 1968.0f, 0.0f, 2102.0f, 0.0f } },
    { 0x28a, { 2358.0f, 12.0f, 2425.0f, 0.0f } },
    { EFF_NO_PAR | 0x111 },
    { 0 },
};
static EFF_SET effSet3[2] = {
    { 0x28b, { 2194.0f, 17.0f, 2679.0f, 0.0f } },
    { 0 },
};
static EFF_SET effSet4[4] = {
    { 0x28c, { 2360.0f, 12.0f, 2595.0f, 0.0f } },
    { 0x28d, { 2361.0f, 12.0f, 2385.0f, 0.0f } },
    { EFF_NO_PAR | 0x111 },
    { 0 },
};
static EFF_SET effSet5[3] = {
    { 0x289, { 1968.0f, 0.0f, 2102.0f, 0.0f } },
    { 0x28a, { 2358.0f, 12.0f, 2425.0f, 0.0f } },
    { 0 },
};
static EFF_SET effSet6[4] = {
    { 0x289, { 1968.0f, 0.0f, 2102.0f, 0.0f } },
    { 0x28a, { 2358.0f, 12.0f, 2425.0f, 0.0f } },
    { EFF_NO_PAR | 0x111 },
    { 0 },
};
static EFF_SET effSet7[2] = {
    { 0x40000002 }, /* the bit is not taken away: emi_set() gets it too */
    { 0 },
};
static EFF_SET *effSetTbl[r00a::EFF_NUM] = { effSet0, effSet1, effSet2, effSet3, effSet4, effSet5, effSet6, effSet7 };

/* For each hit object that the player passes: the group of effects that burns from then on, and cScroll::clipNo
   (which part of the ground is drawn), -1 = as before. */
static u32 hitEffTbl[r00a::HIT_NUM] = { 2, 1, 5, 7, 3, 7, 3, 4, 2, 5, 2, 6 };
static int hitClipTbl[r00a::HIT_NUM] = { -1, -1, 4, 1, 2, 1, -1, -1, 0, 4, 0, 5 };

/* The areas near a fire: min x, max x, min z, max z. */
VEC r00a::m_squarePosTbl[SQUARE_NUM] = {
    { 1710.0f, 2440.0f, 2100.0f, 2390.0f },
    { 2000.0f, 2170.0f, 2380.0f, 2800.0f },
    { 1780.0f, 2170.0f, 2380.0f, 2800.0f }
};

/* Single fires, heard from their position. */
VEC r00a::m_firePosTbl[4] = {
    { 1330.0f, 12.0f, 3920.0f, 0.0f },
    { 1380.0f, 12.0f, 3920.0f, 0.0f },
    { 1280.0f, 12.0f, 3920.0f, 0.0f },
    { POS_END, POS_END, POS_END, 0.0f }
};

void cEv00a_OpenGate02::Event_Init()
{
    Flg_on(Sys.roomFlag, r00a::FLAG_EFF_OFF);
}

void cEv00a_OpenGate02::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00a::MDL_GATE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00a::MDL_GATE_WALL];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00a::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(2);
    Scenario->call_Msg(MSG_AKECHI_1, 0);
    Flg_on(Sys.roomFlag, r00a::FLAG_EFF_ON);
}

void cEv00a_OpenGate02::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00a::MDL_GATE_WALL, 0, true);
}

void cEv00a_BossAppear::Event_Init()
{
    Scenario->change_StageBGM(48, 100, 220, 1);
    Scenario->Cancel_TimeEvent(r00a::FLAG_MSG_0);
    Scenario->Cancel_TimeEvent(r00a::FLAG_MSG_1);
    Scenario->Cancel_TimeEvent(r00a::FLAG_MSG_2);
}

void cEv00a_BossAppear::Event_End()
{
    Scenario->revive_Dead_or_Alive(r00a::FLAG_BOSS_DIE, 1);
    pEmGroupInfo->setNaviMapEffect(UNIT_AKECHI, cEmGroupInfo::NAVI_EFFECT_SHORT);
    pEmGroupInfo->unitDispSet(UNIT_GUARD, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 1, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 2, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 3, 1);
}

void cEv00a_BossAppear::Event_FinalEnd()
{
    pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + 1, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + 2, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + 3, 1, 1);
}

void cEv00a_BossDie::Event_Init()
{
}

void cEv00a_BossDie::Event_End()
{
    Flg_on(Sys.roomFlag, r00a::FLAG_WIN);
}

void cEv00a_Win::Event_Init()
{
}

void cEv00a_Win::Event_End()
{
    u32 i;

    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
    for (i = r00a::MDL_INNER; i < r00a::MDL_INNER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_Off();
    for (i = r00a::MDL_OUTER; i < r00a::MDL_OUTER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_Off();
}

void cEv00a_Destroy01_A::Event_End()
{
    Scenario->Set_TimeEvent(r00a::FLAG_DESTROY01_B, 600);
}

void cEv00a_Destroy01_B::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_DESTROY01, 1);
    pEmGroupInfo->unitDispSet(UNIT_DESTROY01 + 1, 1);
    pEmGroupInfo->unitDispSet(UNIT_DESTROY01 + 2, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_DESTROY01, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_DESTROY01 + 1, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_DESTROY01 + 2, 1, 1);
}

void cEv00a_Destroy06_A::Event_End()
{
    Scenario->Set_TimeEvent(r00a::FLAG_DESTROY06_B, 600);
}

void cEv00a_Destroy06_B::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_DESTROY06, 1);
    pEmGroupInfo->unitDispSet(UNIT_DESTROY06 + 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_DESTROY06, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_DESTROY06 + 1, 1, 1);
}

void cEv00a_AkechiMessage::Event_End()
{
    u32 no;

    if (Flg_ck(Sys.roomFlag, r00a::FLAG_MSG_0))
        no = MSG_AKECHI_0;
    else if (Flg_ck(Sys.roomFlag, r00a::FLAG_MSG_1))
        no = MSG_AKECHI_1;
    else
        no = MSG_AKECHI_2;
    Scenario->call_Msg(no, 0);
}

r00a::r00a()
{
}

r00a::~r00a()
{
}

/* The hit objects of FLAG_HIT, FLAG_DISP_INNER and FLAG_DISP_OUTER tell in which part of the castle the player is. The
   three messages of Akechi are events without a cutscene. */
void r00a::r_Initialize()
{
    set_All_Event_Num(11);
    set_Event(FLAG_OPEN_GATE02, &evOpenGate02, 2222, 2313, NULL);
    set_Event(FLAG_BOSS_APPEAR, &evBossAppear, 2124, 2367, NULL);
    set_Event(FLAG_BOSS_DIE, &evBossDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_WIN, &evWin, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DESTROY01_A, &evDestroy01A, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DESTROY01_B, &evDestroy01B, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DESTROY06_A, &evDestroy06A, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DESTROY06_B, &evDestroy06B, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_MSG_0, &evAkechiMessage, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_MSG_1, &evAkechiMessage, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_MSG_2, &evAkechiMessage, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_BOSS_DIE, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_WIN, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY deadOrAlive[4] = {
        { EM_GATE, FLAG_OPEN_GATE02, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_AKECHI, FLAG_BOSS_DIE, 0 },
        { EM_GATE, FLAG_DESTROY01_A, CHR_CHECK_ON },
        { EM_DESTROY06, FLAG_DESTROY06_A, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(4, deadOrAlive);

    CHRCHCKSETONLY charaRange[1] = { { EM_AKECHI, FLAG_BOSS_APPEAR, CHR_CHECK_ON } };
    set_Chara_range(1, charaRange);

    HOESETONLY hitObj[14] = {
        { FLAG_HIT + 0, MDL_HIT + 0, HIT_OBJ_NORMAL },
        { FLAG_HIT + 1, MDL_HIT + 1, HIT_OBJ_NORMAL },
        { FLAG_HIT + 2, MDL_HIT + 2, HIT_OBJ_NORMAL },
        { FLAG_HIT + 3, MDL_HIT + 3, HIT_OBJ_NORMAL },
        { FLAG_HIT + 4, MDL_HIT + 4, HIT_OBJ_NORMAL },
        { FLAG_HIT + 5, MDL_HIT + 5, HIT_OBJ_NORMAL },
        { FLAG_HIT + 6, MDL_HIT + 6, HIT_OBJ_NORMAL },
        { FLAG_HIT + 7, MDL_HIT + 7, HIT_OBJ_NORMAL },
        { FLAG_HIT + 8, MDL_HIT + 8, HIT_OBJ_NORMAL },
        { FLAG_HIT + 9, MDL_HIT + 9, HIT_OBJ_NORMAL },
        { FLAG_HIT + 10, MDL_HIT + 10, HIT_OBJ_NORMAL },
        { FLAG_HIT + 11, MDL_HIT + 11, HIT_OBJ_NORMAL },
        { FLAG_DISP_INNER, MDL_HIT_INNER, HIT_OBJ_NORMAL },
        { FLAG_DISP_OUTER, MDL_HIT_OUTER, HIT_OBJ_NORMAL }
    };
    set_Hit_Obj_Event(14, hitObj);

    GENESETONLY gene[12] = {
        { 111, 1 }, { 117, 2 }, { 123, 3 }, { 134, 4 }, { 140, 5 }, { 146, 6 }, { 152, 7 }, { 158, 8 }, { 164, 9 }, { 170, 10 },
        { 176, 11 }, { 182, 12 }
    };
    set_Generater(12, gene);

    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_START_1, -1);
    set_StMsg(MSG_START_2, -1);
    set_StMsg(MSG_AIM, UNIT_AKECHI);

    u32 hideMdl[2] = { MDL_GATE_OPEN, MDL_GATE_WALL };
    for (u32 i = 0; i < 2; i++)
        pScrSetWork->mdl[hideMdl[i]]->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(MDL_GATE_WALL, 1, false);
    seTimer = 0;
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void r00a::r_Release()
{
}

void r00a::StartEvt_Init()
{
    VEC pos = { 1944.0f, 0.0f, 1772.0f };

    g_rScr->SetEvClip(3);
    effect_sys.emi_set(EFF_START_FIRE, pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)EFF_KIND_FIRE, 0, 2);
}

void r00a::StartEvt_End()
{
    u32 i;

    effect_sys.eff_del(EFF_START_FIRE, EFF_KIND_FIRE, NULL, NULL, 0);
    Flg_on(Sys.roomFlag, FLAG_EFF + 1);
    eff_set(1);
    g_rScr->SetEvClip(0);
    for (i = MDL_OUTER; i < MDL_OUTER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_On();
    Scenario->Set_TimeEvent(FLAG_MSG_0, 3600);
    Scenario->Set_TimeEvent(FLAG_MSG_1, 10800);
    Scenario->Set_TimeEvent(FLAG_MSG_2, 18000);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

void r00a::Clear_End()
{
    /* No spawn point of enemies is left. */
    if (check_Generater())
        set_SpecialMission(1);
}

void r00a::r_Move()
{
    eff_move();
    disp_ctrl();
}

void r00a::r_NotStopPause_Move()
{
    SEMove();
}

void r00a::r_NotStopEvent_Move()
{
    if (Flg_ck(Sys.roomFlag, FLAG_EFF_OFF)) {
        Flg_off(Sys.roomFlag, FLAG_EFF_OFF);
        for (u32 i = 0; i < EFF_NUM; i++) {
            if (Flg_ck(Sys.roomFlag, FLAG_EFF + i)) {
                eff_reset(i);
                break;
            }
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_EFF_ON)) {
        Flg_off(Sys.roomFlag, FLAG_EFF_ON);
        for (u32 i = 0; i < EFF_NUM; i++) {
            if (Flg_ck(Sys.roomFlag, FLAG_EFF + i)) {
                eff_set(i);
                break;
            }
        }
    }
}

void r00a::eff_set(u32 no)
{
    EFF_SET *eff = effSetTbl[no];

    while (eff->no) {
        if (eff->no & EFF_NO_PAR)
            effect_sys.par_set(eff->no & EFF_NO_MASK, 0, no + EFF_KIND_FIRE);
        else
            effect_sys.emi_set(eff->no, eff->pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)(no + EFF_KIND_FIRE), 0, 2);
        eff++;
    }
}

void r00a::eff_reset(u32 no)
{
    EFF_SET *eff = effSetTbl[no];

    while (eff->no) {
        if (eff->no & EFF_NO_PAR)
            effect_sys.par_del(eff->no & EFF_NO_MASK, no + EFF_KIND_FIRE, NULL, 1);
        else
            effect_sys.eff_del_fire(eff->no, no + EFF_KIND_FIRE, NULL, NULL);
        eff++;
    }
}

void r00a::eff_move()
{
    int drawMax = 15;

    for (u32 i = 0; i < HIT_NUM; i++) {
        if (Flg_ck(Sys.roomFlag, FLAG_HIT + i)) {
            if (Flg_ck(Sys.roomFlag, FLAG_HIT_3))
                EmCtrl.emDrawMax = drawMax;
            Flg_off(Sys.roomFlag, FLAG_HIT + i);
            if (hitClipTbl[i] != -1)
                g_rScr->SetEvClip(hitClipTbl[i]);
            if (!Flg_ck(Sys.roomFlag, FLAG_EFF + hitEffTbl[i])) {
                for (u32 j = 0; j < EFF_NUM; j++) {
                    if (j != hitEffTbl[i]) {
                        Flg_off(Sys.roomFlag, FLAG_EFF + j);
                        eff_reset(j);
                    }
                }
                Flg_on(Sys.roomFlag, FLAG_EFF + hitEffTbl[i]);
                eff_set(hitEffTbl[i]);
            }
        } else if (!Flg_ck(Sys.roomFlag, FLAG_EFF + hitEffTbl[i])) {
            revive_Hit_Obj_Event(FLAG_HIT + i, 1);
        }
    }
}

void r00a::disp_ctrl()
{
    cScrSetMdl *mdl;
    u32 i;

    if (Flg_ck(Sys.roomFlag, FLAG_DISP_INNER)) {
        Flg_off(Sys.roomFlag, FLAG_DISP_INNER);
        revive_Hit_Obj_Event(FLAG_DISP_INNER, 1);
        for (i = MDL_INNER; i < MDL_INNER_END; i++) {
            mdl = pScrSetWork->mdl[i];
            mdl->Forced_Hide_Off();
        }
        for (i = MDL_OUTER; i < MDL_OUTER_END; i++) {
            mdl = pScrSetWork->mdl[i];
            mdl->Forced_Hide_On();
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_DISP_OUTER)) {
        Flg_off(Sys.roomFlag, FLAG_DISP_OUTER);
        revive_Hit_Obj_Event(FLAG_DISP_OUTER, 1);
        for (i = MDL_OUTER; i < MDL_OUTER_END; i++) {
            mdl = pScrSetWork->mdl[i];
            mdl->Forced_Hide_Off();
        }
        for (i = MDL_INNER; i < MDL_INNER_END; i++) {
            mdl = pScrSetWork->mdl[i];
            mdl->Forced_Hide_On();
        }
    }
}

/* Every SE_INTERVAL frames the sound of the fire, near or far by the area of the player; elsewhere single fires near the camera. */
void r00a::SEMove()
{
    u32 frame = Sys.vsyncCount;
    u32 now = Sys.vsyncCount;

    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_END)) {
        seTimer = frame % SE_INTERVAL;
        return;
    }
    now %= SE_INTERVAL;
    if (seTimer >= now) {
        VEC unused; /* not used */
        VEC pos;
        copyVec(pos, pPl->getWMat2()[3]);
        if (pos[2] < 2100.0f) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_NEAR, 0);
        } else if (isInternalSquare(m_squarePosTbl[SQUARE_FAR_0])) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_FAR, 0);
        } else if (isInternalSquare(m_squarePosTbl[SQUARE_NEAR])) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_NEAR, 0);
        } else if (isInternalSquare(m_squarePosTbl[SQUARE_FAR_1])) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_FAR, 0);
        } else {
            u8 i = 0;
            while (m_firePosTbl[i][0] != POS_END) {
                VEC firePos;
                copyVec(firePos, m_firePosTbl[i]);
                if (isInternalCameraSquare(firePos)) {
                    SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_3D, firePos, 0, 0, 0, 0);
                }
                i++;
            }
        }
    }
    seTimer = now;
}
