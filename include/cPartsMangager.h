#ifndef CPARTSMANGAGER_H
#define CPARTSMANGAGER_H

#include "types.h"
#include "cInstanceParts.h"
#include "cMemory.h"
#include "cOriginParts.h"

union QWORD;
struct _PLAYER_PARAM;
class cObj;

/* A texture that is sent anew for each picture: who sends it. */
struct PRTS_INFO
{
    int partsNo; /* 0x0: in cPartsManager::originParts */
    int vramNo;  /* 0x4 */
};

/* Which file has the texture of a piece, for pieces that share one. */
struct PARTS_TEX_NO
{
    int kind;  /* 0x0 */
    int texNo; /* 0x4 */
};

/* All pieces of the models. A combined model is put together from pieces of up to 32 kinds: clothes, arms, head... */
class cPartsManager
{
public:
    enum
    {
        PARTS_TAG_MAX = 512,
        ORIGIN_PARTS_MAX = 384,
        INSTANCE_MAX = 3102,
        DRAW_MAX = 30, /* models that wear the same piece */
        PRTS_MAX = 16,
        PARTS_KIND_MAX = 32,
        PARTS_KIND_NUM = 20, /* those that have files */
        PARTS_KIND_UNIQ = 12, /* from here on no textures are shared: other00 to other07 */
        PARTS_FILE_MAX = 100
    };

    cPartsManager();
    ~cPartsManager();
    void RelateOriginPartsWithMdb();
    void LoadPartsDataDBM(cObj *obj, cMemory::HEAP_KIND heap, int type);
    void LoadPartsData(cObj *obj, cMemory::HEAP_KIND heap, int type);
    void LoadPartsDataSingle(int kind, cObj *obj, cMemory::HEAP_KIND heap, int type);
    void ReleasePartsData(cObj *obj, cMemory::HEAP_KIND heap);
    void LoadPartsData(u32 *mdbData, cMemory::HEAP_KIND heap, int type);
    void LoadPartsDataSingle(int kind, u32 *mdbData, cMemory::HEAP_KIND heap, int type);
    void ReleasePartsData(u32 *mdbData, cMemory::HEAP_KIND heap);
    void LoadPartsTextureDBM(u32 *mdbData, cMemory::HEAP_KIND heap, int type);
    void GetPartsTexNo(int kind, int no, int *texKind, int *texNo);
    void LoadPartsTexture(u32 *mdbData, cMemory::HEAP_KIND heap, int type);
    void ReleasePartsTexure(u32 *mdbData, cMemory::HEAP_KIND heap);
    void RoomInit();
    void InitPRTSInfo();
    void SetPRTSInfo(int partsNo);
    int GetVramNoFromPRTSInfo(int partsNo);
    void PrepareRealTimeSendFlag();
    void LoadTextureUniqList();
    void Release();
    void SetDrawData(cObj *obj);
    void Init();
    void Reset();
    void SetOriginParts(int no, cOriginParts *parts);
    void AddInstanceParts(int no, cObj *obj, int alpha);
    void SetGlobalMatrix2DMA(u8, u8, QWORD *, PARTS_TRANS_TAGS *);
    void PrepareTrans();
    void SetOT();
    /* Forgets who shows the parts. */
    void InitVector()
    {
        for (int i = 0; i < ORIGIN_PARTS_MAX; i++) {
            for (int j = 0; j < DRAW_MAX; j++)
                drawList[i][j] = NULL;
            numDraw[i] = 0;
            for (int j = 0; j < DRAW_MAX; j++)
                drawListAlpha[i][j] = NULL;
            numDrawAlpha[i] = 0;
        }
    }
    void PrepareBGEvent();
    void RetBGEvent();

    PARTS_TAGS partsTag[PARTS_TAG_MAX];             /* 0x00000 */
    cOriginParts *originParts[ORIGIN_PARTS_MAX];    /* 0x1A000: the pieces of all models that are in memory */
    cInstanceParts instanceParts[INSTANCE_MAX];     /* 0x1A600: what is drawn in this picture */
    cInstanceParts *drawList[ORIGIN_PARTS_MAX][DRAW_MAX];      /* 0x206F0: the same, for each piece */
    int numDraw[ORIGIN_PARTS_MAX];                  /* 0x2BAF0 */
    cInstanceParts *drawListAlpha[ORIGIN_PARTS_MAX][DRAW_MAX]; /* 0x2C0F0: the transparent ones */
    int numDrawAlpha[ORIGIN_PARTS_MAX];             /* 0x374F0 */
    PRTS_INFO prtsInfo[PRTS_MAX];                   /* 0x37AF0 */
    int numPrtsInfo;                                /* 0x37B70 */
    u8 *realTimeSendFlag;                           /* 0x37B74: for each of originParts: it sends its texture */
    int numOriginParts;                             /* 0x37B78 */
    int numInstanceParts;                           /* 0x37B7C */
    int sentVramNo;                                 /* 0x37B80: the last texture that is sent anew for this picture */
    int *texUniqList;                               /* 0x37B84: which textures are the same; at its start the offset of each kind */
    /* size 0x37B90 */
};

extern cOriginParts *pgOriginParts;
extern cPartsManager *grPartsManager;
/* The number of the first file of each kind on the disc. */
extern int partsFileOfs[cPartsManager::PARTS_KIND_NUM];
extern int partsTexOfs[cPartsManager::PARTS_KIND_NUM];
extern int g_numDrawCObj;
extern int g_numDrawEfm;
extern cOriginParts gOriginParts[cPartsManager::ORIGIN_PARTS_MAX];
extern cPartsManager gPartsManager;
/* The files of the pieces that are loaded, by kind and number. */
extern u32 *pPartsMdlTbl[cPartsManager::PARTS_KIND_MAX][cPartsManager::PARTS_FILE_MAX];
extern u32 *pPartsTexTbl[cPartsManager::PARTS_KIND_MAX][cPartsManager::PARTS_FILE_MAX];

/* Matrices on the scratchpad, and behind the last one of it in the main memory. */
void ResetSpramMat();
MTX *GetSpramMat();
MTX *GetSpramMat(int no);

#endif
