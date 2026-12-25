#ifndef ROOMBASE_H
#define ROOMBASE_H

#include "cObj.h"
#include "cADX.h"
#include "cEmGroupInfo.h"
#include "cIdDrawManager.h"
#include "cPl.h"

/* x, y and z in the last entry of a table of places. */
#define POS_END 4294967296.0f

/* An event of a room: a short scene with its own camera. Every room derives its own ones. */
class cREvt
{
public:
    enum /* spFlag */
    {
        SPFLAG_LAST_EVENT = 0x1 /* it runs also when the last commander is beaten */
    };
    enum /* eventNo, cameraNo */
    {
        EVT_NONE = 0xFFFFFFFF
    };

    cREvt() {}
    virtual ~cREvt() {}
    virtual int Event_Move();
    virtual void Event_Init() {}
    virtual void Event_End() {}
    virtual void Event_FinalEnd() {}
    int Event_Load();
    void set_Evt_ang_Cam(u32 event, u32 camera)
    {
        eventNo = event;
        cameraNo = camera;
    }
    u32 get_Event_No() { return eventNo; }
    u32 get_Camera_No() { return cameraNo; }
    void set_EvtPos(f32 *p) { copyVec(pos, p); }
    f32 *get_EvtPos() { return pos; }
    void set_Spflag(u8 flag, u8 on)
    {
        if (on == 1)
            spFlag |= flag;
        else
            spFlag &= ~flag;
    }
    int ck_Spflag(u8 flag) { return (spFlag & flag) != 0; }
    void clear_Spflag() { spFlag = 0; }

protected:
    u8 spFlag;    /* 0x00: SPFLAG_LAST_EVENT */
    u32 eventNo;  /* 0x04: the scene, or EVT_NONE */
    u32 cameraNo; /* 0x08: its camera, or EVT_NONE */
    VEC pos;      /* 0x10 */
    enum /* loadStep */
    {
        LOAD_INIT = 0,
        LOAD_SCENE = 1,
        LOAD_CAMERA_INIT = 2,
        LOAD_CAMERA = 3,
        LOAD_END = 4
    };
    u32 loadStep; /* 0x20 */
};

/* The battle is won. */
class cEv_StageClear : public cREvt
{
public:
    cEv_StageClear() {}
    virtual ~cEv_StageClear() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The player is beaten. */
class cEv_Pl_Dead : public cREvt
{
public:
    cEv_Pl_Dead() {}
    virtual ~cEv_Pl_Dead() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The flags of a room (SYSTEM_WORK::roomFlag). Below 224: the numbers of its events. */
enum ROOM_FLAG
{
    ROOM_FLAG_WIN = 224,      /* the last enemy commander is beaten */
    ROOM_FLAG_LOSE = 225,     /* the player is beaten, or the time is over */
    ROOM_FLAG_CLEAR_EVT = 226, /* cEv_StageClear runs */
    ROOM_FLAG_DEAD_EVT = 227, /* cEv_Pl_Dead runs */
    ROOM_FLAG_SPECIAL = 228,
    ROOM_FLAG_WIN_MSG = 229,  /* won; the last message is still shown */
    ROOM_FLAG_BOSS_DIE = 230, /* the last commander falls */
    ROOM_FLAG_END = 231       /* the battle is over */
};

/* The effects of r001 that a scene ends too: the snow, and the snowstorm of an ambush */
enum
{
    EFF_R001_STORM = 506,
    EFF_R001_STORM_PAR = 509,
    EFF_R001_SNOW_PAR_2 = 510, /* from the start to the end */
    EFF_R001_SNOW_PAR = 629,
    EFF_R001_SNOW = 630
};

/* What all rooms have in common. */
class RoomBase
{
public:
    enum CHR_CHECK_FLAG
    {
        CHR_CHECK_ON = 0x1,    /* it is looked at from the start */
        CHR_CHECK_KEY = 0x2,   /* he gets the sign KEY_BUSYOU */
        CHR_CHECK_GROUP = 0x4, /* the place of his group counts, not his own */
        CHR_CHECK_HIT = 0x8    /* blows can hit him before the player is near */
    };
    /* When a commander is beaten or comes near, an event starts. */
    struct CHRCHCKSETONLY
    {
        u16 emId;    /* 0x00 */
        u32 eventNo; /* 0x04 */
        u8 flag;     /* 0x08: CHR_CHECK_FLAG */
    };
    enum HIT_OBJ_KIND
    {
        HIT_OBJ_ONCE = 1,  /* revive_Hit_Obj_Event() does not switch it on again */
        HIT_OBJ_ALWAYS = 2, /* it stays on when it was hit */
        HIT_OBJ_NORMAL = 3 /* neither: off when it was hit, until revive_Hit_Obj_Event() */
    };
    /* When an object is hit, an event starts. */
    struct HOESETONLY
    {
        u16 eventNo; /* 0x00 */
        u16 mdlNo;   /* 0x02 */
        u8 kind;     /* 0x04: HIT_OBJ_KIND */
    };
    /* A place where enemies come from. */
    struct GENESETONLY
    {
        u16 emId;  /* 0x00 */
        u8 geneNo; /* 0x02 */
    };
    /* A unit that walks along a path. */
    struct ROOTMOVEONLY
    {
        u32 unitNo; /* 0x00 */
        u32 rootNo; /* 0x04 */
        u8 kind;    /* 0x08 */
    };
    /* The models that were hit in this frame. */
    struct FLAG_OBJ
    {
        int num;     /* 0x00 */
        void *mdl[10]; /* 0x04 */
    };
    enum COMMON_FLAG
    {
        COMMON_NO_EVENT = 1,  /* no event starts any more */
        COMMON_LAST_EVENT = 2 /* only events with their spFlag start */
    };

    /*
     * Messages of all rooms, by their number. Behind a message comes a line that somebody speaks. Often it is one of
     * eight: the player, three of his men, the lord of the enemies, the enemies with the nameId 1 and 2, an enemy soldier.
     */
    enum COMMON_MSG
    {
        MSG_LIFE_LOW = 2,          /* 4: the player has little life left */
        MSG_BARE_HAND = 8,         /* at the start with PL_EQUIP_BARE_HAND */
        MSG_BOSS_DIE_ANSWER = 20,  /* two lines of each of the eight */
        MSG_GATE_OPEN = 50,        /* one for each gate of the room */
        MSG_KILL_FIRST_ANSWER = 60, /* 4, for MSG_KILL_50 */
        MSG_GENE_DIE = 69,         /* a place where enemies came from is taken; 5 lines behind it */
        MSG_BOSS_DIE_PL = 90,      /* by nameId: the last words of one that the player can be too */
        MSG_KILL_ANSWER = 110,     /* for MSG_KILL_100 and up; two lines of each of the eight */
        MSG_KILL_MANY_ANSWER = 130, /* for MSG_KILL_500 and up; one line of each */
        MSG_BOSS_DIE_4 = 140,      /* the lord of the enemies, when four with a name are beaten */
        MSG_BOSS_DIE_8 = 141,
        MSG_BOSS_DIE = 360,        /* by nameId: he is beaten */
        MSG_RANDOM = 400,          /* 10: in place of any other line with PL_EQUIP_RANDOM_VOICE */
        MSG_FIRST_TALK = 460,      /* by nameId, two for each: the first lines when the player is near */
        MSG_ENGUN_TOUTYAKU = 499,  /* friends have come to help; 3 lines behind it */
        MSG_SINGUN_KAISI = 510,    /* the friends begin to march */
        MSG_BATTLE = 520,          /* by nameId: he sees the player */
        MSG_FRIEND_HURRY = 549,    /* a friend can stand it for 45 more seconds; 3 lines behind it, as for the next three */
        MSG_FRIEND_DANGER = 559,   /* 20 seconds */
        MSG_FRIEND_DIE = 569,      /* he is lost */
        MSG_FRIEND_SAVED = 579,    /* the player came in time */
        MSG_LIFE_THIRD = 590,      /* by nameId: he has a third of his life left */
        MSG_TALK = 700,            /* by nameId, ten for each: the others */
        MSG_KILL_25 = 850,         /* 10, by turns: 25 more are beaten */
        MSG_KILL_50 = 880,         /* so many are beaten */
        MSG_KILL_100,
        MSG_KILL_150,
        MSG_KILL_200,
        MSG_KILL_250,
        MSG_KILL_300,
        MSG_KILL_350,
        MSG_KILL_400,
        MSG_KILL_450,
        MSG_KILL_500,
        MSG_KILL_600,
        MSG_KILL_700,
        MSG_KILL_800,
        MSG_KILL_900,
        MSG_KILL_1000,
        MSG_KILL_2000,
        MSG_KILL_3000,
        MSG_KILL_4000,
        MSG_KILL_5000,
        MSG_KILL_6000,
        MSG_KILL_7000,
        MSG_KILL_8000,
        MSG_KILL_9000,
        MSG_KILL_10000
    };
    enum BOSS_DIE_STEP /* the camera shows how the last commander falls */
    {
        BOSS_DIE_NONE = 0,
        BOSS_DIE_START = 1,
        BOSS_DIE_CAMERA = 2,
        BOSS_DIE_END = 3
    };
    enum MISSION_PANEL_STEP /* a picture that explains what is to be done */
    {
        PANEL_NONE = 0,
        PANEL_DELAY = 1,      /* missionPanelWait */
        PANEL_WAIT_EVENT = 2, /* another scene still uses the screen */
        PANEL_LOAD_START = 3,
        PANEL_LOAD = 4,
        PANEL_INIT = 5,
        PANEL_BLACK = 6,      /* the picture goes black, then the panel comes */
        PANEL_APPEAR = 7,
        PANEL_WAIT_BUTTON = 8,
        PANEL_CLOSE = 9,
        PANEL_FREE = 10,
        PANEL_END = 11
    };
    enum START_EVT_STEP /* the scene before the battle */
    {
        START_EVT_NONE = 0,
        START_EVT_WAIT_STREAM = 1,
        START_EVT_INIT = 2,
        START_EVT_CURTAIN = 3,
        START_EVT_CAMERA = 4,
        START_EVT_BLACK = 5,
        START_EVT_END = 6, /* the battle begins */
        START_EVT_FREE = 7
    };
    enum EVENT_STEP /* move_Event() */
    {
        EVENT_START = 0, /* the picture goes black meanwhile */
        EVENT_LOAD = 1,
        EVENT_WAIT_BLACK = 2,
        EVENT_CALL = 3,
        EVENT_PLAY = 4,
        EVENT_END = 5,
        EVENT_FINAL = 6  /* a moment later */
    };

    RoomBase();
    virtual ~RoomBase();
    virtual void r_Initialize() = 0;
    virtual void r_Release() = 0;
    virtual void r_Move() = 0;
    virtual void r_NotStopEvent_Move() {}
    virtual void r_NotStopPause_Move() {}
    virtual int room_TimeEffect(u32 no, u32 &frame) { return 1; }
    virtual int room_EventEffect(u32 no) { return 1; }
    FLAG_OBJ *get_FlagObj() { return &flagObj; }
    void set_BaseGeneNum(u32 num) { generaterNum = num; }
    u32 get_BaseGeneNum() { return generaterNum; }
    virtual void end_StMsg() {}
    virtual void StartEvt_Init() {}
    virtual void StartEvt_End() {}
    cEnemy *get_EvtArrow() { return evtArrow; }
    void set_BossDieCam(u8 on) { bossDieCam = on; }
    void *getStageCSTex() { return stageCSTex; }
    int ck_Common_Flag(u8 flag) { return (commonFlag & flag) != 0; }
    void set_SpecialMission(u8 on) { specialMission = on; }
    u8 get_SpecialMission() { return specialMission; }
    void set_WinCkMsg(u16 no) { winCkMsg = no; }
    u32 get_EventNum() { return allEventNum; }
    virtual void Clear_End() {}
    u8 get_BossDieEvtFlag() { return bossDieStep; }

    void RoomBase_init();
    void RoomBase_init_startEvt();
    void RoomBase_Release();
    void move_BossDieEvt();
    void move_MissionPanel();
    void move_StartEvt();
    void RoomBase_move();
    void move_SpecialFlag();
    void killMsgCall(u32 no, u32 num);
    int get_killMsg(u32 no, u32 num);
    int plDieCntMatagiCk(u32 count);
    void StopCharactor();
    void HideCharactor();
    void StartCharactor();
    void ShowCharactor();
    void set_Generater(u32 num, GENESETONLY *data);
    void ch_GeneDie();
    void Move_Generater(u32 no);
    int Output_BaseGene(u32 no);
    int check_Generater();
    int check_EmDeadorAlive(cEmGroupInfo::EM_INFO *info);
    void check_Dead_or_Alive();
    void set_Dead_or_Alive(u32 num, CHRCHCKSETONLY *data);
    int revive_Dead_or_Alive(u32 eventNo, u8 on);
    int revive_Hit_Obj_Event(u32 eventNo, u8 on);
    void check_Hit_Obj_Event();
    void set_Hit_Obj_Event(u32 num, HOESETONLY *data);
    void set_Chara_range(u32 num, CHRCHCKSETONLY *data);
    void check_Chara_range(u32 no);
    void flagoff_Chara_range(u32 eventNo);
    int revive_Chara_range(u32 eventNo, u8 on);
    int check_Pl_to_Chara(cEmGroupInfo::EM_INFO *info);
    int check_Pl_to_Group(cEmGroupInfo::EM_GROUP_INFO *group);
    void set_All_Event_Num(u32 num);
    void set_Event(u32 eventNo, cREvt *evt, u32 sceneNo, u32 cameraNo, f32 *pos);
    void set_Evt_Spflag(u32 eventNo, u8 flag, u8 on);
    void check_Event();
    /* last: nothing comes behind it, the battle stays hidden. */
    int move_Event(cREvt *evt, u8 last);
    int Set_TimeEvent(u32 eventNo, u32 time);
    int Cancel_TimeEvent(u32 eventNo);
    void CountDown_TimeEvent();
    void set_Root_Move(u32 num, ROOTMOVEONLY *data);
    void check_Root_Move();
    /* cEmGroupInfo::UNIT_STATE, 4 = the unit is not in the list. */
    int get_Root_Move_flag(u32 unitNo);
    void call_GateOpMsg(u32 no);
    void call_EngunToutyaku();
    void call_SingunKaisi();
    /* One of the num messages from no on, by chance; 0 = just this one. */
    void call_Msg(u32 no, u32 num);
    void check_Player();
    /* A message at the start of the battle; unitNo: the unit that blinks on the map meanwhile, -1 = none. */
    void set_StMsg(u32 no, int unitNo);
    void move_StMsg();
    void check_StMsgEff();
    int eventLoad(u32 no);
    void eventCall(u32 no, u32 cameraNo, f32 *pos);
    int eventCamLoad(u32 no);
    void eventCamLoadBlock(u32 no);
    void eventCamCall(u32 no, f32 *pos);
    void resetCamera();
    void setMissionPanel(u32 no, int time);
    int isMissionPanelMode();
    void change_StageBGM(u32 no, u32 fadeOutTime, u32 fadeInTime, u8 back);
    void fadeout_StageBGM(u32 fadeTime);
    void check_StageBGM();
    void create_EvtArrow();
    void delete_EvtArrow();
    void set_Common_Flag(u8 flag, u8 on);
    int set_PanelAfterMsg(u32 no, u32 msgNo);
    void check_PanelAfterMsg();
    int loadMissonPanel(u32 no);
    int isInternalCameraSquare(f32 *pos);
    int isInternalSquare(f32 *square);
    int checkSquareSE(f32 *outer, f32 *inner);
    void BossDie_Second();

protected:
    /* All of these follow the lists that a room gives in r_Initialize. */
    struct GENERATER
    {
        s8 on;                              /* 0x00 */
        u8 geneNo;                          /* 0x01 */
        u16 emId;                           /* 0x02 */
        s16 num;                            /* 0x04: how many times enemies still come */
        cEmGroupInfo::EM_INFO *info;        /* 0x08 */
        cEmGroupInfo::EM_GROUP_INFO *group; /* 0x0C */
        SET_GENE_DATA *gene;                /* 0x10 */
    };
    enum /* CHARA_RANGE::flag */
    {
        CHARA_RANGE_GROUP = 1 /* the place of his group counts, not his own */
    };
    struct CHARA_RANGE
    {
        u8 on;                              /* 0x00 */
        u8 flag;                            /* 0x01: CHARA_RANGE_GROUP */
        u16 emId;                           /* 0x02 */
        u32 eventNo;                        /* 0x04 */
        cEmGroupInfo::EM_INFO *info;        /* 0x08 */
        cEmGroupInfo::EM_GROUP_INFO *group; /* 0x0C */
    };
    struct DEAD_OR_ALIVE
    {
        u8 on;                       /* 0x00 */
        u32 eventNo;                 /* 0x04 */
        cEmGroupInfo::EM_INFO *info; /* 0x08 */
        int field_0x0c;              /* 0x0C: not used */
    };
    struct HIT_OBJ_EVENT
    {
        u8 on;       /* 0x00 */
        u8 kind;     /* 0x01: HIT_OBJ_KIND */
        u32 eventNo; /* 0x04 */
        void *mdl;   /* 0x08 */
    };
    struct ROOT_MOVE
    {
        u8 state;                           /* 0x00: cEmGroupInfo::UNIT_STATE */
        u8 kind;                            /* 0x01 */
        u16 groupFlag;                      /* 0x02: a bit for each group that is dealt with (r00b) */
        u32 unitNo;                         /* 0x04 */
        u32 rootNo;                         /* 0x08 */
        cEmGroupInfo::EM_GROUP_INFO *group; /* 0x0C */
        cEmGroupInfo::EM_UNIT_MOVE *unit;      /* 0x10 */
    };
    struct TIME_EVENT
    {
        u8 on;       /* 0x00 */
        u32 eventNo; /* 0x04 */
        u32 time;    /* 0x08 */
    };
    struct ST_MSG_EFF
    {
        u8 on;      /* 0x00 */
        u32 msgNo;  /* 0x04 */
        int unitNo; /* 0x08 */
    };

public:
    u8 missionPanelStep;                 /* 0x000: MISSION_PANEL_STEP */

protected:
    s8 timeEventOn;                      /* 0x001 */
    u8 specialMission;                   /* 0x002 */
    u8 field_0x003[2];                   /* 0x003: not used */
    u8 eventStep;                        /* 0x005: EVENT_STEP */
    u8 bgmBack;                          /* 0x006: the old music comes back after the event */
    u8 bossDieCam;                       /* 0x007: the camera shows how the last commander falls */
    u8 commonFlag;                       /* 0x008: COMMON_FLAG */
    u16 plKillMsgNo;                     /* 0x00A: which line comes next: MSG_KILL_25, */
    u16 emDieMsgNo;                      /* 0x00C: MSG_GENE_DIE, */
    u16 engunMsgNo;                      /* 0x00E: MSG_ENGUN_TOUTYAKU */
    u16 killMsgNo;                       /* 0x010: 0 to 7: who speaks next (get_killMsg) */
    u16 killMsgKind;                     /* 0x012: and which of his two lines */
    u16 winCkMsg;                        /* 0x014: the last line of a battle that is won */
    int lifeMsgWait;                     /* 0x018: frames until MSG_LIFE_LOW can come again */
    int lifeMsgNo;                       /* 0x01C */
    int lifeMsgOn;                       /* 0x020: the player has little life, the message was shown */
    u32 stMsgNum;                        /* 0x024 */
    u32 stMsg[10];                       /* 0x028: the messages after the start */
    u32 stMsgEffNum;                     /* 0x050 */
    u32 eventNow;                        /* 0x054 */
    u32 allEventNum;                     /* 0x058 */
    u32 generaterNum;                    /* 0x05C */
    u32 charaRangeNum;                   /* 0x060 */
    u32 deadOrAliveNum;                  /* 0x064 */
    u32 hitObjEventNum;                  /* 0x068 */
    int field_0x06c;                     /* 0x06C: not used */
    u32 rootMoveNum;                     /* 0x070 */
    u32 timer;                           /* 0x074 */
    u8 *bossDieCamData;                  /* 0x078 */
    void *evNameTex;                     /* 0x07C */
    void *stageCSTex;                    /* 0x080 */
    void *missionPanelTex[12];           /* 0x084 */
    int missionPanelLoadStep;            /* 0x0B4 */
    int missionPanelLoadId;              /* 0x0B8 */
    u32 frame;                           /* 0x0BC */
    cREvt **allEvent;                    /* 0x0C0 */
    GENERATER *generater;                /* 0x0C4 */
    CHARA_RANGE *charaRange;             /* 0x0C8 */
    DEAD_OR_ALIVE *deadOrAlive;          /* 0x0CC */
    HIT_OBJ_EVENT *hitObjEvent;          /* 0x0D0 */
    int field_0x0d4;                     /* 0x0D4: not used */
    ROOT_MOVE *rootMove;                 /* 0x0D8 */
    cPl *pPl;                            /* 0x0DC */
    cEnemy *evtArrow;                    /* 0x0E0 */
    FLAG_OBJ flagObj;                    /* 0x0E4 */
    TIME_EVENT timeEvent[10];            /* 0x110 */
    ST_MSG_EFF stMsgEff[10];             /* 0x188 */
    cEv_StageClear evStageClear;         /* 0x200 */
    cEv_Pl_Dead evPlDead;                /* 0x230 */
    u8 panelAfterMsg;                    /* 0x260: a panel comes when a message is over */
    u32 panelAfterMsgNo;                 /* 0x264 */
    u32 panelAfterMsgMsgNo;              /* 0x268 */
    cADX::ADXT_CHANNEL bgmChannel;       /* 0x26C */
    cADX::ADXT_CHANNEL oldBgmChannel;    /* 0x270 */
    int stopped;                         /* 0x274: the enemies stood still already before the event */
    cADX::ADXT_CHANNEL startEvtChannel;  /* 0x278 */
    u8 startEvtStep;                     /* 0x27C: START_EVT_STEP */
    u8 bossDieStep;                      /* 0x27D: BOSS_DIE_STEP */
    u8 missionPanelNo;                   /* 0x27E */
    int missionPanelWait;                /* 0x280 */
} __attribute__((aligned(16)));

/* Scenario: the room that is played now. */
#include "cScenario.h"

/* The message no is shown now or was already shown. */
#define MSG_BEGUN(no) (Game.get_pRoom()->get_pCockpit()->isMsgPlay(no) || !Game.get_pRoom()->get_pCockpit()->isMsgStacked(no))

#endif
