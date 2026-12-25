#ifndef ROOMBASE_H
#define ROOMBASE_H

#include "cObj.h"
#include "cADX.h"
#include "cEmGroupInfo.h"
#include "cIdDrawManager.h"
#include "cPl.h"

/* x, y and z in the last entry of a table of positions. */
#define POS_END 4294967296.0f

/* An event of a room, most with a short cutscene and its own camera. Every room derives its own events from it. */
class cREvt
{
public:
    enum /* spFlag */
    {
        SPFLAG_LAST_EVENT = 0x1 /* the event runs even after the enemy lord is defeated */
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
    u32 eventNo;  /* 0x04: the cutscene, or EVT_NONE */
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

/* The battle is lost. */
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
    ROOM_FLAG_WIN = 224,      /* the battle is won: the enemy lord is defeated; r010: the time is up */
    ROOM_FLAG_LOSE = 225,     /* the battle is lost: the player is defeated, his time is up, or what he defends has fallen (r00b, r010) */
    ROOM_FLAG_CLEAR_EVT = 226, /* cEv_StageClear is running */
    ROOM_FLAG_DEAD_EVT = 227, /* cEv_Pl_Dead is running */
    ROOM_FLAG_SPECIAL = 228,
    ROOM_FLAG_WIN_MSG = 229,  /* won; the last message is still displayed */
    ROOM_FLAG_BOSS_DIE = 230, /* the enemy lord falls */
    ROOM_FLAG_END = 231       /* the battle is over */
};

/* The effects of r001 that are also ended by a cutscene: the snow, and the snowstorm of an ambush */
enum
{
    EFF_R001_STORM = 506,     /* the storm: dense white clouds */
    EFF_R001_STORM_PAR = 509,
    EFF_R001_SNOW_PAR = 510,  /* snowflakes, from the start of the battle */
    EFF_R001_FOG_PAR = 629,   /* while there is no storm: the same clouds, hardly visible */
    EFF_R001_FOG = 630,
    EFF_R010_START = 646 /* starts with r010; ended by a cutscene */
};

/* The functions and data shared by all rooms. */
class RoomBase
{
public:
    enum CHR_CHECK_FLAG
    {
        CHR_CHECK_ON = 0x1,    /* checked from the start of the battle */
        CHR_CHECK_KEY = 0x2,   /* he is marked with KEY_BUSYOU */
        CHR_CHECK_GROUP = 0x4, /* uses the position of his group instead of his own */
        CHR_CHECK_HIT = 0x8    /* he can be hit before the player is near */
    };
    /* Starts an event when a commander is defeated or comes near. */
    struct CHRCHCKSETONLY
    {
        u16 emId;    /* 0x00 */
        u32 eventNo; /* 0x04 */
        u8 flag;     /* 0x08: CHR_CHECK_FLAG */
    };
    enum HIT_OBJ_KIND
    {
        HIT_OBJ_ONCE = 1,  /* not reactivated by revive_Hit_Obj_Event() */
        HIT_OBJ_ALWAYS = 2, /* stays active after it was hit */
        HIT_OBJ_NORMAL = 3 /* inactive after it was hit, until revive_Hit_Obj_Event() */
    };
    /* Starts an event when the player touches a model. */
    struct HOESETONLY
    {
        u16 eventNo; /* 0x00 */
        u16 mdlNo;   /* 0x02 */
        u8 kind;     /* 0x04: HIT_OBJ_KIND */
    };
    /* A spawn point of enemies. */
    struct GENESETONLY
    {
        u16 emId;  /* 0x00 */
        u8 geneNo; /* 0x02 */
    };
    /* A unit that follows a route. */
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
        COMMON_NO_EVENT = 1,  /* no more events are started */
        COMMON_LAST_EVENT = 2 /* only events with their spFlag are started */
    };

    /* Numbers of the messages used by all rooms. Most are followed by a spoken answer, often by one of eight
       speakers: the player, three of his men, the enemy lord, the enemies with nameId 1 and 2, an enemy soldier. */
    enum COMMON_MSG
    {
        MSG_LIFE_LOW = 2,          /* 4: the player's health is low */
        MSG_BARE_HAND = 8,         /* at the start of a battle with PL_EQUIP_BARE_HAND */
        MSG_BOSS_DIE_ANSWER = 20,  /* two lines for each of the eight speakers */
        MSG_GATE_OPEN = 50,        /* one for each gate of the room */
        MSG_KILL_FIRST_ANSWER = 60, /* 4, for MSG_KILL_50 */
        MSG_GENE_DIE = 69,         /* an enemy spawn point is captured; followed by 5 lines */
        MSG_BOSS_DIE_PL = 90,      /* by nameId: the last words of a commander who is also a playable character */
        MSG_KILL_ANSWER = 110,     /* for MSG_KILL_100 and above; two lines for each of the eight speakers */
        MSG_KILL_MANY_ANSWER = 130, /* for MSG_KILL_500 and above; one line for each speaker */
        MSG_BOSS_DIE_4 = 140,      /* the enemy lord, when four named enemies are defeated */
        MSG_BOSS_DIE_8 = 141,
        MSG_BOSS_DIE = 360,        /* by nameId: he is defeated */
        MSG_RANDOM = 400,          /* 10: replace any other line with PL_EQUIP_RANDOM_VOICE */
        MSG_FIRST_TALK = 460,      /* by nameId, two for each: the first lines when the player comes near */
        MSG_ENGUN_TOUTYAKU = 499,  /* allied reinforcements have arrived; followed by 3 lines */
        MSG_SINGUN_KAISI = 510,    /* the allies start to march */
        MSG_BATTLE = 520,          /* by nameId: he notices the player */
        MSG_FRIEND_HURRY = 549,    /* an ally can hold out for another 45 seconds; followed by 3 lines, as the next three messages */
        MSG_FRIEND_DANGER = 559,   /* only 20 more seconds */
        MSG_FRIEND_DIE = 569,      /* the ally is lost */
        MSG_FRIEND_SAVED = 579,    /* the player arrived in time */
        MSG_LIFE_THIRD = 590,      /* by nameId: a third of his health is left */
        MSG_TALK = 700,            /* by nameId, ten for each: all other lines */
        MSG_KILL_25 = 850,         /* 10, in turn: another 25 enemies are defeated */
        MSG_KILL_50 = 880,         /* the number of defeated enemies */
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
    enum BOSS_DIE_STEP /* the camera shows the death of the enemy lord */
    {
        BOSS_DIE_NONE = 0,
        BOSS_DIE_START = 1,
        BOSS_DIE_CAMERA = 2,
        BOSS_DIE_END = 3
    };
    enum MISSION_PANEL_STEP /* the panel that explains the mission */
    {
        PANEL_NONE = 0,
        PANEL_DELAY = 1,      /* missionPanelWait */
        PANEL_WAIT_EVENT = 2, /* another cutscene is still using the screen */
        PANEL_LOAD_START = 3,
        PANEL_LOAD = 4,
        PANEL_INIT = 5,
        PANEL_BLACK = 6,      /* waits until the screen is black, then the panel appears */
        PANEL_APPEAR = 7,
        PANEL_WAIT_BUTTON = 8,
        PANEL_CLOSE = 9,
        PANEL_FREE = 10,
        PANEL_END = 11
    };
    enum START_EVT_STEP /* the cutscene before the battle */
    {
        START_EVT_NONE = 0,
        START_EVT_WAIT_STREAM = 1,
        START_EVT_INIT = 2,
        START_EVT_CURTAIN = 3,
        START_EVT_CAMERA = 4,
        START_EVT_BLACK = 5,
        START_EVT_END = 6, /* the battle starts */
        START_EVT_FREE = 7
    };
    enum EVENT_STEP /* move_Event() */
    {
        EVENT_START = 0, /* fades to black */
        EVENT_LOAD = 1,
        EVENT_WAIT_BLACK = 2,
        EVENT_CALL = 3,
        EVENT_PLAY = 4,
        EVENT_END = 5,
        EVENT_FINAL = 6  /* the frames after the event */
    };

    RoomBase();
    virtual ~RoomBase();
    /* Fills the lists of the room: its events (cutscene and camera, EVT_NONE = none), the conditions that start them, the messages
       of the start, the routes and the spawn points. Also hides the models of the open gates. */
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
    /* last: nothing follows, the battle stays hidden. */
    int move_Event(cREvt *evt, u8 last);
    int Set_TimeEvent(u32 eventNo, u32 time);
    int Cancel_TimeEvent(u32 eventNo);
    void CountDown_TimeEvent();
    void set_Root_Move(u32 num, ROOTMOVEONLY *data);
    void check_Root_Move();
    /* Returns the cEmGroupInfo::UNIT_STATE; 4 = the unit is not in the list. */
    int get_Root_Move_flag(u32 unitNo);
    void call_GateOpMsg(u32 no);
    void call_EngunToutyaku();
    void call_SingunKaisi();
    /* Shows a random one of the num messages starting at no; num 0 = always message no. */
    void call_Msg(u32 no, u32 num);
    void check_Player();
    /* Adds a message for the start of the battle; unitNo: the unit that blinks on the map meanwhile, -1 = none. */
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
    void change_StageBGM(u32 no, u32 fadeOutTime, u32 fadeInTime, u8 shortFade);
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
    /* The following structs correspond to the lists that a room passes in r_Initialize. */
    struct GENERATER
    {
        s8 on;                              /* 0x00 */
        u8 geneNo;                          /* 0x01 */
        u16 emId;                           /* 0x02 */
        s16 num;                            /* 0x04: how many more groups of enemies can appear */
        cEmGroupInfo::EM_INFO *info;        /* 0x08 */
        cEmGroupInfo::EM_GROUP_INFO *group; /* 0x0C */
        SET_GENE_DATA *gene;                /* 0x10 */
    };
    enum /* CHARA_RANGE::flag */
    {
        CHARA_RANGE_GROUP = 1 /* uses the position of his group instead of his own */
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
        u16 groupFlag;                      /* 0x02: one bit for each group that has been handled (r00b) */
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
    u8 bgmShortFade;                     /* 0x006: 1 = when the event ends, the fades of the music that still run are shortened to 10 frames */
    u8 bossDieCam;                       /* 0x007: 1 = the camera shows the death of the enemy lord */
    u8 commonFlag;                       /* 0x008: COMMON_FLAG */
    u16 plKillMsgNo;                     /* 0x00A: number of the next line: MSG_KILL_25, */
    u16 emDieMsgNo;                      /* 0x00C: MSG_GENE_DIE, */
    u16 engunMsgNo;                      /* 0x00E: MSG_ENGUN_TOUTYAKU */
    u16 killMsgNo;                       /* 0x010: 0 to 7: the last speaker; get_killMsg() goes on to the next one */
    u16 killMsgKind;                     /* 0x012: which of the speaker's two lines */
    u16 winCkMsg;                        /* 0x014: the last message after a victory */
    int lifeMsgWait;                     /* 0x018: frames until MSG_LIFE_LOW can come again */
    int lifeMsgNo;                       /* 0x01C */
    int lifeMsgOn;                       /* 0x020: 1 = the player's health is low and the message was shown */
    u32 stMsgNum;                        /* 0x024 */
    u32 stMsg[10];                       /* 0x028: the messages after the start of the battle */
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
    u8 panelAfterMsg;                    /* 0x260: 1 = a panel follows after the message */
    u32 panelAfterMsgNo;                 /* 0x264 */
    u32 panelAfterMsgMsgNo;              /* 0x268 */
    cADX::ADXT_CHANNEL bgmChannel;       /* 0x26C */
    cADX::ADXT_CHANNEL oldBgmChannel;    /* 0x270 */
    int stopped;                         /* 0x274: 1 = the enemies were already frozen before the event */
    cADX::ADXT_CHANNEL startEvtChannel;  /* 0x278 */
    u8 startEvtStep;                     /* 0x27C: START_EVT_STEP */
    u8 bossDieStep;                      /* 0x27D: BOSS_DIE_STEP */
    u8 missionPanelNo;                   /* 0x27E */
    int missionPanelWait;                /* 0x280 */
} __attribute__((aligned(16)));

/* Scenario: the current room. */
#include "cScenario.h"

/* True if message no is being shown or was already shown. */
#define MSG_BEGUN(no) (Game.get_pRoom()->get_pCockpit()->isMsgPlay(no) || !Game.get_pRoom()->get_pCockpit()->isMsgStacked(no))

#endif
