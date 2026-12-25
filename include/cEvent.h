#ifndef CEVENT_H
#define CEVENT_H

#include "CockpitParts_Event.h"
#include "cADX.h"
#include "types.h"
#include "vec.h"

class cEnemyHuman;
class cEm35;
class cObj;
class cScrSetMdlWait;

/* The file number of an unused entry. */
#define EVT_FILE_NONE 0x19A6

/* What a line of a cutscene does (EVT_WORK::cmd). */
enum EVT_CMD
{
    EVT_CMD_MDL = 0,        /* moves the player or an enemy */
    EVT_CMD_SCR_MDL = 1,    /* moves a model of the scenery */
    EVT_CMD_2 = 2,
    EVT_CMD_MSG = 3,
    EVT_CMD_FLAG_ON = 4,    /* sets a flag of the room */
    EVT_CMD_FLAG_OFF = 5,
    EVT_CMD_SCR_SHOW = 6,
    EVT_CMD_SCR_HIDE = 7,
    EVT_CMD_COCKPIT = 8,    /* the image of a commander, of victory or defeat */
    EVT_CMD_DOOR = 9,
    EVT_CMD_END = 100
};

/* The object that a line moves (EVT_WORK::mdlKind). */
enum EVT_MDL_KIND
{
    EVT_MDL_PLAYER = 0,
    EVT_MDL_ENEMY = 1
};

/* One line of a cutscene, as stored in its file. */
struct EVT_WORK
{
    enum
    {
        MOT_MAX = 8,
        FLAG_NO_PLACE = 1, /* the model keeps its position */
        PARTNER_ENEMY = 255 /* kind: no is on the back of partnerNo */
    };

    int startFrame;       /* 0x00 */
    u16 cmd;              /* 0x04: EVT_CMD */
    u16 flag;             /* 0x06 */
    f32 angY;             /* 0x08 */
    VEC pos;              /* 0x10: relative to the origin of the cutscene */
    VEC field_0x20;       /* 0x20: not used, 0, 0, 0, 1 in every line of the files but EVT_CMD_END */
    int no;               /* 0x30: number of the enemy, scenery model or image */
    int field_0x34;       /* 0x34: not used, 0 in every file */
    u8 motNo[MOT_MAX];    /* 0x38: the motions, played one after the other */
    u8 motLoop[MOT_MAX];  /* 0x40: how often each motion is played; a soldier plays the first one once less if it is more than 1 */
    u8 field_0x48[0x8];   /* 0x48: not used, 0 in every file */
    s8 motFile;           /* 0x50: 0 = a motion of the model itself */
    u8 field_0x51;        /* 0x51: not used, 1 in every line but EVT_CMD_END */
    u8 kind;              /* 0x52: EVT_CMD_COCKPIT: EventType + 1; EVT_CMD_DOOR: number of the door, 0 = no is used; EVT_CMD_MDL: PARTNER_ENEMY */
    u8 field_0x53;        /* 0x53: not used, 0 in every file */
    u8 motNum;            /* 0x54 */
    u8 mdlKind;           /* 0x55: EVT_MDL_KIND */
    u8 msgNo;             /* 0x56 */
    u8 field_0x57;        /* 0x57: padding, 0 in every file */
    int partnerNo;        /* 0x58: the enemy that it rides, or the number of the flag */
    int time;             /* 0x5C: the model is hidden this many frames after startFrame */
    u8 field_0x60[0x40];  /* 0x60: not used, 0 in every file */
    /* size 0xA0 */
};

/* The header of a cutscene file; its lines follow. */
struct EVENT_COMMAND_LIST
{
    u16 field_0x00;     /* 0x0: not used, 0 in every file */
    u16 workNum;        /* 0x2: number of lines without the last one, EVT_CMD_END; never read */
    int endFrame;       /* 0x4 */
    EVT_WORK *work;     /* 0x8: set when the file is loaded */
    /* size 0xC */
};

/* A model that takes part in the cutscene. */
struct EVT_MODEL
{
    VEC posOld;              /* 0x00: position before the cutscene */
    VEC angOld;              /* 0x10 */
    VEC partnerPosOld;       /* 0x20 */
    VEC partnerAngOld;       /* 0x30 */
    cEm35 *umaOld;           /* 0x40 */
    u16 humanFlagOld;        /* 0x44 */
    cEnemyHuman *em;         /* 0x48 */
    cEnemyHuman *partner;    /* 0x4C: the model that it rides */
    cScrSetMdlWait *scrMdl;  /* 0x50 */
    void *mot;               /* 0x54 */
    void *seq;               /* 0x58 */
    int motIdx;              /* 0x5C */
    u16 cmd;                 /* 0x60: EVT_CMD */
    u16 mdlKind;             /* 0x62: EVT_MDL_KIND */
    u8 loopCnt;              /* 0x64 */
    u8 selfMove;             /* 0x65: 1 = it plays its motions itself (cPl::set_eventMotionData) */
    u32 motFileNo;           /* 0x68 */
    int motSet;              /* 0x6C */
    /* size 0x70 */
};

/* The files of a cutscene. */
struct EVT_FILE
{
    u32 no;                   /* 0x00 */
    EVENT_COMMAND_LIST *list; /* 0x04 */
    u32 *sound;               /* 0x08: numbers of its visual effects (three lists), music and vibration */
    u8 *vib;                  /* 0x0C */
    u32 vibNo;                /* 0x10 */
    u32 vibNum;               /* 0x14 */
};

struct EVT_CAM_FILE
{
    u32 no;   /* 0x0 */
    u8 *data; /* 0x4 */
};

/* A pair of motion files, loaded before the cutscene. */
struct EVT_MOT_FILE
{
    u32 motFileNo; /* 0x00 */
    u32 seqFileNo; /* 0x04 */
    int motFile;   /* 0x08: EVT_WORK::motFile */
    int emId;      /* 0x0C */
    void *mot;     /* 0x10 */
    void *seq;     /* 0x14 */
};

/* Plays the cutscenes: models, their motions and the camera. */
class cEvent
{
public:
    cEvent();
    ~cEvent();
    void evtDataLoadInit();
    int evtDataLoad(u32 no);
    int evtDataLoadSub(EVENT_COMMAND_LIST *);
    void evtCall(u32);
    void evtCallAtPos(u32 no, u32 cameraNo, f32 *pos);
    int evtCamDataLoad(u32 no);
    void evtCamDataLoadBlock(u32 no);
    void evtCamFree();
    void evtCamCallAtPos(u32 no, f32 *pos);
    void evtSet(EVENT_COMMAND_LIST *);
    void *getPkmPtr(u32);
    void *getPksPtr(u32);
    void loadPkmSet(EVT_WORK *);
    void evtObjMdlInit(EVT_WORK *);
    void evtObjMdlInitDebug(EVT_WORK *);
    void evtScrMdlInit(EVT_WORK *);
    int evtMove(u32);
    int evtMdlMove(EVT_WORK *, u32, u32);
    int evtScrMdlMove(EVT_WORK *, u32, u32);
    void evtExit();
    cObj *getEvtMdlPtrEff(u32, u32);
    cScrSetMdlWait *getEvtScrMdlPtrEff(u32);
    int Initialize();
    void Release();
    void pkmFree();
    int plEventCk();
    void evtEndLight(int);
    void evtStartLight(int);
    void setEvtMot();
    void setEvtMotDebug();

    enum
    {
        MODEL_MAX = 20,
        FILE_MAX = 1
    };
    enum /* moveState */
    {
        MOVE_INIT = 0,
        MOVE_WAIT_STREAM = 1,
        MOVE_PLAY = 2
    };
    enum
    {
        CAMERA_NONE = 0xFFFFFFFF
    };

    EVT_MODEL model[MODEL_MAX];     /* 0x000 */
    EVT_FILE file[FILE_MAX];        /* 0x8C0 */
    EVT_CAM_FILE camFile[FILE_MAX]; /* 0x8D8 */
    int fileNum;                    /* 0x8E0 */
    int camFileNum;                 /* 0x8E4 */
    int playing;                    /* 0x8E8 */
    EVT_WORK *work;                 /* 0x8EC */
    u32 modelNum;                   /* 0x8F0 */
    int frame;                      /* 0x8F4 */
    int endFrame;                   /* 0x8F8 */
    VEC pos;                        /* 0x900: origin of the cutscene */
    int moveState;                  /* 0x910 */
    cADX::ADXT_CHANNEL channel;     /* 0x914: the channel of its music */
    int camLoadState;               /* 0x918 */
    int camLoadId;                  /* 0x91C */
    u32 loadState;                  /* 0x920 */
    int loadId;                     /* 0x924 */
    int loadCnt;                    /* 0x928 */
    int field_0x92c;                /* 0x92C: only set to 0 */
    int loadSubState;               /* 0x930 */
    int loadSubId;                  /* 0x934 */
    u32 motFileCnt;                 /* 0x938 */
    int field_0x93c;                /* 0x93C: not used */
    int loadErrorCnt;               /* 0x940: failed read attempts in a row */
    u32 motFileNum;                 /* 0x944 */
    u16 endState;                   /* 0x948 */
    u16 ending;                     /* 0x94A */
    u32 endCnt;                     /* 0x94C */
    int cockpitOn;                  /* 0x950 */
    int field_0x954;                /* 0x954: only set to 0 */
    u32 cameraNo;                   /* 0x958: the camera file, CAMERA_NONE */
    int streamWait;                 /* 0x95C */
    void *cinemaTex;                /* 0x960 */
    EVT_MOT_FILE motFile[MODEL_MAX]; /* 0x964 */
    int cockpitType;                /* 0xB44: EventType */
    int cockpitNo;                  /* 0xB48 */
    int useCockpit;                 /* 0xB4C */
    int useCinemaScope;             /* 0xB50 */
    u32 doorNo;                     /* 0xB54 */
    int doorType;                   /* 0xB58: DoorEventType */
    int useDoor;                    /* 0xB5C */
    u8 fogR;                        /* 0xB60: this and the following members save the lighting before the cutscene */
    u8 fogG;                        /* 0xB61 */
    u8 fogB;                        /* 0xB62 */
    VEC ambScr;                     /* 0xB70 */
    VEC ambChr;                     /* 0xB80 */
    /* size 0xB90 */
};

extern cEvent Event;

#endif
