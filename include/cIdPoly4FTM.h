#ifndef CIDPOLY4FTM_H
#define CIDPOLY4FTM_H

#include "cIdObject.h"
#include "libgs.h"

/* A square with a texture whose place and form are given directly, such as the pictures of a movie. */
class cIdPoly4FTM : public cIdObject
{
public:
    cIdPoly4FTM();
    cIdPoly4FTM(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot);
    virtual ~cIdPoly4FTM();
    void SetUV(f32 left, f32 top, f32 right, f32 bottom);
    void SetUV(f32 *uv);
    void GetUV(f32 *uv);
    virtual void Reset();
    void SetVramInfo(u32 texNo);
    void SetTexManager(cTexManager *texManager);
    void SetVramInfo(VRAM_INFO *vramInfo);
    virtual int Trans(u32 *packet, u32 *end);
    virtual int SetOT();
    virtual void getPoly(PolyData *data) const;
    virtual void setPoly(const PolyData *data);

    void SetTexInfo(u32 addr, u32 width, u32 format, u32 widthBits, u32 heightBits)
    {
        tex0.TBP0 = addr;
        tex0.TBW = width >> 6;
        tex0.PSM = format;
        tex0.TW = widthBits;
        tex0.TH = heightBits;
    }
    void SetRealTimeFlag(int flag) { realTimeFlag = flag; }
    VRAM_INFO *GetVramInfo() { return &Vinfo[texManager->getVinfoNo(texNo)]; }
    u32 GetTexNo() { return texNo; }
    cTexManager *GetTexManager() { return texManager; }

    u8 field_0xb0[0x44]; /* 0xB0: not used by any function */
    f32 uv[4];               /* 0x0F4: left, top, right, bottom, 0 to 1 */
    VRAM_INFO *vramInfo;     /* 0x104 */
    u32 texNo;               /* 0x108: counted by texManager */
    int realTimeFlag;        /* 0x10C: 1 = the texture that is sent anew for each picture */
    cTexManager *texManager; /* 0x110 */
    sceGsTex0 tex0;          /* 0x118 */
    /* size 0x120 */
};

#endif
