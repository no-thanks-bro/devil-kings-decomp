#ifndef CIDPOLY4GT_H
#define CIDPOLY4GT_H

#include "cIdObject.h"
#include "libgs.h"

/* A textured quad with a colour for each vertex: rgba is the upper left one. */
class cIdPoly4GT : public cIdObject
{
public:
    cIdPoly4GT();
    cIdPoly4GT(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot);
    virtual ~cIdPoly4GT();
    void SetUV(f32 left, f32 top, f32 right, f32 bottom);
    void SetUV(f32 *uv);
    void SetRgba1(const f32 *rgba);
    void SetRgba2(const f32 *rgba);
    void SetRgba3(const f32 *rgba);
    virtual void Reset();
    void SetVramInfo(VRAM_INFO *vramInfo);
    void SetVramInfo(u32 texNo);
    virtual int Trans(u32 *packet, u32 *end);
    virtual int SetOT();
    void SetTexManager(cTexManager *texManager);
    virtual void getPoly(PolyData *data) const;
    virtual void setPoly(const PolyData *data);

    VRAM_INFO *GetVramInfo() { return &Vinfo[texManager->getVinfoNo(texNo)]; }
    u32 GetTexNo() { return texNo; }
    cTexManager *GetTexManager() { return texManager; }

    u8 field_0xb0[0x50]; /* 0xB0: not used */
    f32 uv[4];               /* 0x100: left, top, right, bottom, 0 to 1 */
    VEC rgba1;               /* 0x110: lower right */
    VEC rgba2;               /* 0x120: upper right */
    VEC rgba3;               /* 0x130: lower left */
    u32 texNo;               /* 0x140: index in texManager */
    cTexManager *texManager; /* 0x144 */
    VRAM_INFO *vramInfo;     /* 0x148 */
    /* size 0x150 */
};

#endif
