#ifndef CIDSTRMANAGER_H
#define CIDSTRMANAGER_H

#include "sub_mori.h"
#include "types.h"

struct PolyData;

/* The names and texts that are pictures. */
class cIdStrManager
{
public:
    cIdStrManager();
    ~cIdStrManager();
    void Initialize(int mode);
    void ReleaseTexture(u32);
    void ReleaseTextureALL();
    void Release();
    void InitFrame();
    int RegistTexture(int, u32, int, int);
    int RegistTexture(const char *, u32, int, int);
    int RegistTexture(void *, u32, u32, int, int);
    int RegistCharacter(f32 *, f32 *, f32 *, int, int, u32, u32);
    void RegistCharacter(PolyData *, int, int);
    int RegistEventBG(f32 *, f32 *, f32 *, int, int, u32);
    void RegistEventBG(PolyData *, int, int);
    void Trans(u32 *packet, u32 *end);
    void SetOT();
    void SetOTUnderFilter();

    void *field_0x00; /* 0x000 */
    int field_0x04;   /* 0x004 */
    int field_0x08;   /* 0x008 */
    /* size 0xC or more */
};

class cAsyncLoadRTManager
{
public:
    cAsyncLoadRTManager();
    ~cAsyncLoadRTManager();
    void init();
    int release();
    void registTexture(u32, u32, int);
    void releaseTexture(u32);
    int isLoadStart(u32);
    int isLoadEnd(u32);
    void loading();
    int RegistPoly(int, f32 *, f32 *, f32 *, u32);
    int RegistPoly(int, PolyData *);
    int RegistPolyEv(int, f32 *, f32 *, f32 *, u32);
    int RegistPolyEv(int, PolyData *);

    cLoadAsync field_0x00;  /* 0x000 */
    int field_0x18;         /* 0x018 */
    u8 field_0x1c[784];     /* 0x01C ?: 28 of 0x1c bytes, cLoadAsync first in each */
    cLoadAsync field_0x32c; /* 0x32C */
    /* size 0x344 or more */
};

extern cIdStrManager *grIdStrManager;

extern u8 gIdStrManager[0x40]; /* 0x583E00 ? */

#endif
