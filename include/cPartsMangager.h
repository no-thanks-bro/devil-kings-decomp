#ifndef CPARTSMANGAGER_H
#define CPARTSMANGAGER_H

#include "types.h"
#include "cInstanceParts.h"
#include "cMemory.h"
#include "cOriginParts.h"

union QWORD;
struct _PLAYER_PARAM;
class cObj;

class cPartsManager
{
public:
    enum
    {
        ORIGIN_MAX = 384,
        INSTANCE_MAX = 30
    };

    cPartsManager();
    ~cPartsManager();
    void RelateOriginPartsWithMdb();
    void LoadPartsDataDBM(cObj *, cMemory::HEAP_KIND, int);
    void LoadPartsData(cObj *, cMemory::HEAP_KIND, int);
    void LoadPartsDataSingle(int, cObj *, cMemory::HEAP_KIND, int);
    void ReleasePartsData(cObj *, cMemory::HEAP_KIND);
    void LoadPartsData(u32 *, cMemory::HEAP_KIND, int);
    void LoadPartsDataSingle(int, u32 *, cMemory::HEAP_KIND, int);
    void ReleasePartsData(u32 *, cMemory::HEAP_KIND);
    void LoadPartsTextureDBM(u32 *, cMemory::HEAP_KIND, int);
    void GetPartsTexNo(int, int, int *, int *);
    void LoadPartsTexture(u32 *, cMemory::HEAP_KIND, int);
    void ReleasePartsTexure(u32 *, cMemory::HEAP_KIND);
    void RoomInit();
    void InitPRTSInfo();
    void SetPRTSInfo(int);
    int GetVramNoFromPRTSInfo(int);
    void PrepareRealTimeSendFlag();
    void LoadTextureUniqList();
    void Release(); /* return type ? */
    void SetDrawData(cObj *);
    void Init(); /* return type ? */
    void Reset();
    void SetOriginParts(int, cOriginParts *);
    void AddInstanceParts(int, cObj *, int);
    void SetGlobalMatrix2DMA(u8, u8, QWORD *, PARTS_TRANS_TAGS *);
    void PrepareTrans();
    void SetOT();
    /* Forgets who shows the parts. */
    void InitVector()
    {
        for (int i = 0; i < ORIGIN_MAX; i++) {
            for (int j = 0; j < INSTANCE_MAX; j++)
                instance[i][j] = NULL;
            instanceNum[i] = 0;
            for (int j = 0; j < INSTANCE_MAX; j++)
                instance2[i][j] = NULL;
            instance2Num[i] = 0;
        }
    }
    void PrepareBGEvent();
    void RetBGEvent();

    int field_0x00[2];                  /* 0x000 ? */
    int field_0x08[2];                  /* 0x008 ? */
    int field_0x10[2];                  /* 0x010 ? */
    int field_0x18[2];                  /* 0x018 ? */
    int field_0x20[2];                  /* 0x020 ? */
    int field_0x28[2];                  /* 0x028 ? */
    int field_0x30[2];                  /* 0x030 ? */
    u8 field_0x38[106432];              /* 0x038 ?: 6652 of 0x10 bytes, long first in each */
    u8 field_0x19ff8[0x8];              /* 0x19FF8 */
    cOriginParts *field_0x1a000;        /* 0x1A000 */
    void *field_0x1a004[383];           /* 0x1A004 ? */
    cObj *field_0x1a600;                /* 0x1A600 ? */
    cOriginParts *field_0x1a604;        /* 0x1A604 ? */
    cInstanceParts field_0x1a608[3101]; /* 0x1A608 */
    cInstanceParts *instance[ORIGIN_MAX][INSTANCE_MAX];  /* 0x206F0: who shows each part */
    int instanceNum[ORIGIN_MAX];                         /* 0x2BAF0 */
    cInstanceParts *instance2[ORIGIN_MAX][INSTANCE_MAX]; /* 0x2C0F0: the same for the last argument of AddInstanceParts() */
    int instance2Num[ORIGIN_MAX];                        /* 0x374F0 */
    int field_0x37af0;                  /* 0x37AF0 */
    int field_0x37af4;                  /* 0x37AF4 */
    u8 field_0x37af8[0x4];              /* 0x37AF8 */
    u8 field_0x37afc[112];              /* 0x37AFC ?: 14 of 0x8 bytes, int first in each */
    u8 field_0x37b6c[0x4];              /* 0x37B6C */
    int field_0x37b70;                  /* 0x37B70 */
    int field_0x37b74;                  /* 0x37B74 */
    int field_0x37b78;                  /* 0x37B78 */
    int field_0x37b7c;                  /* 0x37B7C */
    int field_0x37b80;                  /* 0x37B80 ? */
    _PLAYER_PARAM *field_0x37b84;       /* 0x37B84 ? */
    /* size 0x37B88 or more */
};

extern int pgOriginParts; /* 0x2ACE18 ? */
extern cPartsManager *grPartsManager; /* 0x2ACE1C */
extern u8 partsFilePath[0xA0]; /* 0x2ACE20 ? */
extern u8 partsFileName[0x50]; /* 0x2ACEC0 ? */
extern int partsFileMdlExtension; /* 0x2ACF10 ? */
extern int partsFileTexExtension; /* 0x2ACF18 ? */
extern u8 partsFileOfs[0x50]; /* 0x2ACF20 ? */
extern int partsTexOfs[20]; /* 0x2ACF70: number of the first texture file of each kind */
extern u8 ctbl[0x140]; /* 0x2ACFC0 ? */
extern u8 numInstTbl[0x9C]; /* 0x2AD100 ? */
extern int sprMatCt; /* 0x2AD19C ? */
extern int g_numDrawCObj; /* 0x2AD1A0 ? */
extern int g_numDrawEfm; /* 0x2AD1A4 ? */
extern cOriginParts gOriginParts[384]; /* 0x595200 */
extern cPartsManager gPartsManager; /* 0x5C0A00 */
extern u32 *pPartsMdlTbl[32][100]; /* 0x5F8600 */
extern u32 *pPartsTexTbl[32][100]; /* 0x5FB800 */
extern u8 proxyMat[0x3200]; /* 0x5FEA00 ? */
extern u8 testTag[0x80]; /* 0x601C00 ? */

void ResetSpramMat();
int GetSpramMat();
int GetSpramMat(int);

#endif
