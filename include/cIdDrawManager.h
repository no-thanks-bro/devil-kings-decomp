#ifndef CIDDRAWMANAGER_H
#define CIDDRAWMANAGER_H

#include "cIdPoly3F.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4FTM.h"
#include "cIdPoly4G.h"
#include "cIdPoly4GT.h"
#include "cIdPolyChar.h"
#include "vector.h"

/* Hands out the images of the menus and of the display during a battle, and draws them. */
class cIdDrawManager
{
public:
    enum
    {
        BUFFER_NUM = 2,            /* one buffer is written while the other is drawn */
        GAME_BUFFER_SIZE = 0x4000, /* in words */
        ID_BUFFER_SIZE = 0xBFFC,   /* the menus have a larger buffer, in Sys.work */
        ID_BUFFER_STEP = 0xC004,
        POLY_4FTM_MAX = 2,
        POLY_4FTI_MAX = 3
    };

    cIdDrawManager();
    ~cIdDrawManager();
    void SetWriteBuffToGame();
    void SetWriteBuffToID();
    void Initialize(int max3F, int max4F, int max4G, int max4FT, int max4GT, int maxChar);
    void InitializeWork();
    void Release();
    void Reset();
    void ReleaseWork();
    /* These functions return 0 when only one object is left. */
    cIdPoly3F *ReqIdPoly3F();
    cIdPoly4F *ReqIdPoly4F();
    cIdPoly4G *ReqIdPoly4G();
    cIdPoly4FT *ReqIdPoly4FT();
    cIdPoly4GT *ReqIdPoly4GT();
    cIdPolyChar *ReqIdPolyChar();
    cIdPoly4FTM *ReqIdPoly4FTM();
    cIdPoly4FTi *ReqIdPoly4FTI();
    void ReturnIdObject(cIdObject *object);
    void Trans();
    void SetOT();
    /* Empties the lists and reserves memory for all images. */
    void InitVector()
    {
        drawList.clear();
        drawList.reserve(max3F + max4F + max4FT + max4G + max4GT);
        charList.clear();
        charList.reserve(maxChar);
    }

    vector<cIdObject *> drawList; /* 0x00: all images in use except the characters, which cIdStrManager draws */
    vector<cIdObject *> charList; /* 0x10: always empty */
    u32 gameBuffer[BUFFER_NUM][GAME_BUFFER_SIZE] __attribute__((aligned(128))); /* 0x80 */
    u32 *bufferTop[BUFFER_NUM];   /* 0x20080 */
    u32 *bufferNow[BUFFER_NUM];   /* 0x20088 */
    u32 *bufferEnd[BUFFER_NUM];   /* 0x20090 */
    int num3F;                    /* 0x20098: number in use */
    int num4F;                    /* 0x2009C */
    int num4G;                    /* 0x200A0 */
    int num4FT;                   /* 0x200A4 */
    int num4GT;                   /* 0x200A8 */
    int numChar;                  /* 0x200AC */
    int num4FTM;                  /* 0x200B0 */
    int num4FTI;                  /* 0x200B4 */
    int max3F;                    /* 0x200B8 */
    int max4F;                    /* 0x200BC */
    int max4G;                    /* 0x200C0 */
    int max4FT;                   /* 0x200C4 */
    int max4GT;                   /* 0x200C8 */
    int maxChar;                  /* 0x200CC */
    int max4FTM;                  /* 0x200D0 */
    int max4FTI;                  /* 0x200D4 */
    cIdPoly3F *poly3F;            /* 0x200D8 */
    cIdPoly4F *poly4F;            /* 0x200DC */
    cIdPoly4G *poly4G;            /* 0x200E0 */
    cIdPoly4FT *poly4FT;          /* 0x200E4 */
    cIdPoly4GT *poly4GT;          /* 0x200E8 */
    cIdPolyChar *polyChar;        /* 0x200EC */
    cIdPoly4FTM *poly4FTM;        /* 0x200F0 */
    cIdPoly4FTi *poly4FTI;        /* 0x200F4 */
    int isInitialized;            /* 0x200F8 */
    /* size 0x20100 */
};

extern cIdDrawManager *grIdDrawManager;

#endif
