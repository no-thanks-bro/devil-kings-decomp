#ifndef CIDSTRMANAGER_H
#define CIDSTRMANAGER_H

#include "cIdDrawManager.h"
#include "sub_mori.h"

/* Draws letters, and the names and texts that are images. Each texture is sent to the GS again in every frame;
   everything that uses it has to be registered again in every frame and is drawn directly after it. */
class cIdStrManager
{
public:
    enum
    {
        TEXTURE_MAX = 30,
        TEXTURE_POLY_MAX = 300
    };

    enum
    {
        PRIORITY_EVENT_BG = 37 /* SetOTUnderFilter() */
    };

    /* A texture and all the quads that use it. */
    struct TEXTURE
    {
        cIdPolyChar *poly[TEXTURE_POLY_MAX]; /* 0x000 */
        int polyNum;                         /* 0x4B0 */
        cTexManager texManager;              /* 0x4B4 */
        int priority;                        /* 0x4CC: priority of its quads; RegistEventBG() uses PRIORITY_EVENT_BG */
        int isUsed;                          /* 0x4D0 */
        /* size 0x4D4 */
    };

    cIdStrManager();
    ~cIdStrManager();
    void Initialize(int unused);
    void ReleaseTexture(u32 no);
    void ReleaseTextureALL();
    void Release();
    void InitFrame();
    /* Removes all quads from the textures and marks the textures as free. */
    void InitVector()
    {
        if (texture) {
            for (int i = 0; i < TEXTURE_MAX; i++) {
                texture[i].polyNum = 0;
                texture[i].isUsed = 0;
            }
        }
    }
    /* no: index in texture. These functions return 0 if it is already in use. */
    int RegistTexture(int fileNo, u32 no, int vramKind, int priority);
    int RegistTexture(const char *name, u32 no, int vramKind, int priority);
    int RegistTexture(void *file, u32 fileNo, u32 no, int vramKind, int priority);
    int RegistCharacter(f32 *xywh, f32 *uv, f32 *rgba, int no, int clutNo, u32 center, u32 blendType);
    int RegistCharacter(PolyData *data, int no, int clutNo);
    /* An image that covers the screen during an event, drawn under the filter. */
    int RegistEventBG(f32 *xywh, f32 *uv, f32 *rgba, int no, int clutNo, u32 center);
    int RegistEventBG(PolyData *data, int no, int clutNo);
    int Trans(u32 *packet, u32 *end);
    void SetOT();
    void SetOTUnderFilter();

    TEXTURE *texture; /* 0x0: TEXTURE_MAX entries */
    int textureNum;   /* 0x4 */
    int polyNum;      /* 0x8 */
};

extern cIdStrManager *grIdStrManager;

/* Loads textures for grIdStrManager in the background. */
class cAsyncLoadRTManager
{
public:
    struct LOAD
    {
        cLoadAsync file; /* 0x00 */
        int priority;    /* 0x18 */
        /* size 0x1C */
    };

    cAsyncLoadRTManager();
    ~cAsyncLoadRTManager();
    void init();
    /* Returns 0 while a file is still being loaded. */
    int release();
    int registTexture(u32 fileNo, u32 no, int priority);
    void releaseTexture(u32 no);
    int isLoadStart(u32 no);
    int isLoadEnd(u32 no);
    void loading();
    int RegistPoly(int no, f32 *xywh, f32 *uv, f32 *rgba, u32 center);
    int RegistPoly(int no, PolyData *data);
    int RegistPolyEv(int no, f32 *xywh, f32 *uv, f32 *rgba, u32 center);
    int RegistPolyEv(int no, PolyData *data);

    LOAD load[cIdStrManager::TEXTURE_MAX]; /* 0x000 */
    /* size 0x348 */
};

#endif
