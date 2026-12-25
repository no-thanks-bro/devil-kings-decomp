#ifndef CPARTSMANGAGER_H
#define CPARTSMANGAGER_H

#include "types.h"
#include "cInstanceParts.h"
#include "cMemory.h"
#include "cOriginParts.h"

union QWORD;
struct _PLAYER_PARAM;
class cObj;

/* A texture that is sent to the GS again in every frame, and the piece that sends it. */
struct PRTS_INFO
{
    int partsNo; /* 0x0: index in cPartsManager::originParts */
    int vramNo;  /* 0x4 */
};

/* The file with the texture of a piece, for pieces that share one. */
struct PARTS_TEX_NO
{
    int kind;  /* 0x0 */
    int texNo; /* 0x4 */
};

/* All pieces of the models. A combined model is assembled from pieces of up to 32 kinds: clothes, arms, head... */
class cPartsManager
{
public:
    enum
    {
        PARTS_TAG_MAX = 512,
        ORIGIN_PARTS_MAX = 384,
        INSTANCE_MAX = 3102,
        DRAW_MAX = 30, /* models that use the same piece */
        PRTS_MAX = 16,
        PARTS_KIND_MAX = 32,
        PARTS_KIND_NUM = 20, /* the kinds with a name and a file number; only 0 to 11 have pieces */
        PARTS_KIND_UNIQ = 12, /* from this kind on (other00 to other07) there are no textures */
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
    /* Clears the lists of the pieces to draw. */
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
    cOriginParts *originParts[ORIGIN_PARTS_MAX];    /* 0x1A000: the pieces of all loaded models */
    cInstanceParts instanceParts[INSTANCE_MAX];     /* 0x1A600: the pieces drawn in this frame */
    cInstanceParts *drawList[ORIGIN_PARTS_MAX][DRAW_MAX];      /* 0x206F0: the same, sorted by piece */
    int numDraw[ORIGIN_PARTS_MAX];                  /* 0x2BAF0 */
    cInstanceParts *drawListAlpha[ORIGIN_PARTS_MAX][DRAW_MAX]; /* 0x2C0F0: the transparent ones */
    int numDrawAlpha[ORIGIN_PARTS_MAX];             /* 0x374F0 */
    PRTS_INFO prtsInfo[PRTS_MAX];                   /* 0x37AF0 */
    int numPrtsInfo;                                /* 0x37B70 */
    u8 *realTimeSendFlag;                           /* 0x37B74: for each entry of originParts: 1 = it sends its texture; only asked for transparent pieces */
    int numOriginParts;                             /* 0x37B78 */
    int numInstanceParts;                           /* 0x37B7C */
    int sentVramNo;                                 /* 0x37B80: the last texture that was sent again in this frame */
    int *texUniqList;                               /* 0x37B84: which textures are identical; it starts with the offset of each kind */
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
/* The loaded files of the pieces, by kind and number. */
extern u32 *pPartsMdlTbl[cPartsManager::PARTS_KIND_MAX][cPartsManager::PARTS_FILE_MAX];
extern u32 *pPartsTexTbl[cPartsManager::PARTS_KIND_MAX][cPartsManager::PARTS_FILE_MAX];

/* Frees all matrices on the scratchpad except number 0; when they are used up, further ones are taken from main memory. */
void ResetSpramMat();
MTX *GetSpramMat();
MTX *GetSpramMat(int no);

#endif
