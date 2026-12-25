#ifndef CSCRSET_H
#define CSCRSET_H

#include "cMemory.h"
#include "cBlock.h"
#include "cOriginParts.h"
#include "types.h"
#include "vector.h"

union QWORD;
struct _PLAYER_PARAM;
class cObj;
class cScrSetMdl;
class cScrSetMdlST;
class cScrSetMdlWait;

/* The file of a room with its models (SCR_FILE_MODEL). In memory its offsets become addresses. */
struct SCR_MODEL
{
    u32 mdb;       /* 0x00 */
    u32 atari;     /* 0x04: its polygons for cAtariData, 0 = none */
    u32 motion;    /* 0x08 */
    u32 field_0x0c; /* 0x0C: not used by any function */
    u8 hasJoints;  /* 0x10 */
    u8 useCommonMotion; /* 0x11: cScrSet::motionFile instead of motion */
    u8 field_0x12[0xA]; /* 0x12: not used by any function */
    int mdbPtr;    /* 0x1C: what cObjLoad knows it by */
};

struct SCR_MODEL_FILE
{
    u32 num;
    u32 field_0x04[3];  /* 0x04: not used by any function */
    SCR_MODEL model[1]; /* 0x10: num of them */
};

/* The file that says where the models stand (SCR_FILE_SET). */
struct SCR_SET_DATA
{
    u32 modelNo;  /* 0x00: SCR_MODEL_FILE::model */
    u32 flag;     /* 0x04: cScrSetMdl::flag */
    f32 pos[3];   /* 0x08 */
    f32 ang[3];   /* 0x14 */
    u16 uvMdlNo;  /* 0x20: cScrSet::uvMdl, SCR_NO_NUMBER */
    u16 mdlNo;    /* 0x22: cScrSet::mdl, SCR_NO_NUMBER */
    u8 field_0x24[0x10]; /* 0x24: not used by any function */
};

struct SCR_SET_FILE
{
    u32 num;
    u32 uvMdlNum;
    u32 mdlNum;
    u32 field_0x0c[4];    /* 0x0C: not used by any function */
    SCR_SET_DATA data[1]; /* 0x1C: num of them */
};

enum
{
    SCR_NO_NUMBER = 0xFFFF
};

/* The numbers of the files, each counted on by the number of the room or the stage. */
enum
{
    SCR_FILE_COMMON_MOTION = 0x14F0,
    SCR_FILE_MODEL = 0x14F1,
    SCR_FILE_TEXTURE = 0x1505,
    SCR_FILE_SET = 0x151A
};

/* The textures of the models from first to last move. */
struct SCR_UV_SCROLL
{
    int first;
    int last;
    f32 speed;
    f32 angle; /* in degrees */
};

struct SCR_UV_SCROLL_TBL
{
    enum
    {
        UV_SCROLL_MAX = 50
    };

    SCR_UV_SCROLL data[UV_SCROLL_MAX];
};

/* The wind of the stage: it moves the grass and the banners, and blows harder when something calls it. */
struct SCR_WIND
{
    enum STATE
    {
        STATE_START = 0,
        STATE_NORMAL = 1,
        STATE_GUST_START = 2,
        STATE_GUST = 3,
        STATE_GUST_END = 4
    };
    enum
    {
        GUST_SWING_NUM = 5
    };

    VEC dir;         /* 0x00 */
    VEC now;         /* 0x10 */
    VEC base;        /* 0x20: from which a gust swings */
    int state;       /* 0x30 */
    u8 field_0x34[0x4]; /* 0x34: not used by any function */
    f32 power;       /* 0x38 */
    int speed;       /* 0x3C */
    f32 step;        /* 0x40: degrees for each unit of phase */
    int phase;       /* 0x44 */
    int count;       /* 0x48: swings of the gust */
    f32 field_0x4c;  /* 0x4C: only set to 3.5, when a gust begins */
    f32 stagePower;  /* 0x50: windState */
    f32 stageSpeed;  /* 0x54 */
    /* size 0x60 */
};

/* GUESS: what it is for; nothing uses it. */
struct SCR_BLOCK_DATA
{
    int field_0x00[0x130 / 4];
};

/* The scenery of a room. */
class cScrSet
{
public:
    enum
    {
        MDL_MAX = 200,
        ORIGIN_PARTS_MAX = 0x600,
        PARTS_TAGS_MAX = 0xC00,
        BLOCK_NUM = 60, /* squares on each side */
        DRAW_BLOCK_MAX = 27 /* squares near the camera */
    };
    enum FAR_MDL
    {
        FAR_MDL_SKY = 0,
        FAR_MDL_VIEW = 1,
        FAR_MDL_MAX = 10
    };

    cScrSet();
    void SetUvScroll(f32 u, f32 v, int first, int last, f32 speed);
    void CalcUvScroll();
    void InitVector();
    int scrModelSet_Data(u16 roomNo);
    int scrSetModelLoad(u16 roomNo);
    void SetBGFog(int on);
    int scrSetModel_DataTest(u16 roomNo);
    int scrSetModel_DataOld(u16 roomNo);
    int scrSetModel_Data(u16 roomNo);
    void scrWaitMdlInit();
    void scrMdlSysInitStage();
    void scrMdlSysInit();
    void scrMdlSysRelease();
    cScrSetMdl *createScrSet();
    cScrSetMdlWait *createScrSetWait();
    cScrSetMdlST *createScrSetSt();
    void ReqWind();
    void MoveWind();
    void scrMdlTagSetMdl(cScrSetMdl *mdl, int no, u64 attr);
    void scrMdlTagSetMdlTest(cScrSetMdl *mdl, int no, u64 attr);
    void scrMdlTagSetMdlST(cScrSetMdl *mdl, int no, u64 attr, f32 u, f32 v);
    void scrMdlTagSetMdlSTTest(cScrSetMdl *mdl, int no, u64 attr, f32 u, f32 v);
    void scrMdlTransMdl(cScrSetMdl *mdl);
    void scrMdlTransMdlTest(cScrSetMdl *mdl);
    void scrMdlTagSet();
    void scrMdlTagSetTest();
    void scrMdlTrans();
    void scrMdlTransTest();
    /* Only hides the models of the square no. */
    void scrMdlTrans(u32 no);
    void scrMdlWorkRelease(u32 no);
    void scrMdlTagRelease();
    void SetDMATags(PARTS_TAGS *tags, cOriginParts *parts);
    void PrepareTrans(cObj *obj, cOriginParts *parts, PARTS_TAGS *tags);
    void PrepareTransST(cObj *obj, cOriginParts *parts, PARTS_TAGS *tags, f32 u, f32 v);
    void SetGlobalMatrix2DMA(QWORD *packet, PARTS_TRANS_TAGS *tags);
    void setArray(cScrSetMdl *mdl);
    virtual ~cScrSet() {}
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeMdl(void *mdl) { Memory.freeHeap(mdl, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/cScrSet.h", 0); }

    SCR_BLOCK_DATA blockData;                /* 0x000 */
    cBlock<cScrSetMdl> block;                /* 0x130 */
    cScrSetMdl *uvMdl[MDL_MAX];              /* 0x150: the models whose texture moves, by their number */
    cScrSetMdl *mdl[MDL_MAX];                /* 0x470: the models that the room moves or hides, by their number */
    vector<cScrSetMdl *> waitMdl;            /* 0x790: the ones with joints */
    SCR_MODEL *modelTbl;                     /* 0x7A0 */
    u8 field_0x7a4[0x4];                     /* 0x7A4: not used by any function */
    int texture;                             /* 0x7A8: cRoom::scrTex[1] */
    u32 modelNum;                            /* 0x7AC: of modelTbl */
    SCR_MODEL_FILE *modelFile;               /* 0x7B0 */
    u32 uvMdlNum;                            /* 0x7B4: how many of uvMdl[] the room has */
    u32 mdlNum;                              /* 0x7B8: how many of mdl[] the room has */
    SCR_UV_SCROLL_TBL uvScroll;              /* 0x7BC */
    u8 field_0xadc[0x4];                     /* 0xADC: not used by any function */
    f32 uvU;                                 /* 0xAE0 */
    f32 uvV;                                 /* 0xAE4 */
    int field_0xae8;                         /* 0xAE8: only set to 0 */
    int field_0xaec;                         /* 0xAEC: only set to 0 */
    int field_0xaf0;                         /* 0xAF0: only set to 0 */
    void *motionFile;                        /* 0xAF4: the motions that all rooms share */
    f32 alphaFogRate;                        /* 0xAF8: these two as in cScroll, but for the models */
    f32 alphaFogZ;                           /* 0xAFC */
    cScrSetMdl *farMdl[FAR_MDL_MAX];         /* 0xB00: FAR_MDL */
    cOriginParts *originParts[ORIGIN_PARTS_MAX]; /* 0xB28 */
    PARTS_TAGS *partsTags[PARTS_TAGS_MAX];   /* 0x2328 */
    int farMdlDisp;                          /* 0x5328 */
    int envNo;                               /* 0x532C: the entry of envTags that is filled next */
    SCR_WIND wind;                           /* 0x5330 */
    /* 0x5390: virtual table */
    /* size 0x53A0 */
};

extern cScrSet *pScrSetWork;

enum
{
    SCR_STAGE_MAX = 40,
    SCR_MODEL_MAX = 256,
    SCR_ENV_MAX = 300
};

extern int uvsLoadTbl[SCR_STAGE_MAX]; /* the file with the SCR_UV_SCROLL_TBL of each stage, -1 = none */
extern f32 windState[SCR_STAGE_MAX + 1][2]; /* power and speed of the wind in each stage */
extern vector<cOriginParts *> originPartsListTbl[SCR_MODEL_MAX]; /* the parts of each model of cScrSet::modelTbl */
extern PARTS_ENV_NC_TAGS envTags[2][SCR_ENV_MAX]; /* for each of the two pictures */

#include "cScrSetMdl.h"

#endif
