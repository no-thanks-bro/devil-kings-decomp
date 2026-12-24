#ifndef CIDPOLY4FT_H
#define CIDPOLY4FT_H

#include "cIdObject.h"
#include "libgs.h"

/* A square with a texture. */
class cIdPoly4FT : public cIdObject
{
public:
    cIdPoly4FT();
    cIdPoly4FT(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot);
    virtual ~cIdPoly4FT();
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

    void SetRealTimeFlag(int flag) { realTimeFlag = flag; }
    VRAM_INFO *GetVramInfo() { return &Vinfo[texManager->getVinfoNo(texNo)]; }
    u32 GetTexNo() { return texNo; }
    cTexManager *GetTexManager() { return texManager; }

    u8 field_0xb0[0x44]; /* 0xB0: not used by any function */
    f32 uv[4];               /* 0xF4: left, top, right, bottom, 0 to 1 */
    VRAM_INFO *vramInfo;     /* 0x104 */
    u32 texNo;               /* 0x108: counted by texManager */
    int realTimeFlag;        /* 0x10C: 1 = the texture that is sent anew for each picture */
    cTexManager *texManager; /* 0x110 */
    /* size 0x120 */
};

/* The same with whole numbers: pixels of the screen and of the texture. */
class cIdPoly4FTi : public cIdObject
{
public:
    cIdPoly4FTi();
    virtual void Reset();
    virtual int Trans(u32 *packet, u32 *end);
    void SetVramInfo(u32 texNo);
    void SetTexManager(cTexManager *texManager);
    void SetVramInfo(VRAM_INFO *vramInfo);
    virtual int SetOT();
    virtual void getPoly(PolyData *data) const;
    virtual void setPoly(const PolyData *data);
    virtual ~cIdPoly4FTi() {}

    void SetRgbai(int *rgba)
    {
        rgbai[0] = rgba[0];
        rgbai[1] = rgba[1];
        rgbai[2] = rgba[2];
        rgbai[3] = rgba[3];
    }
    void SetUVi(int left, int top, int right, int bottom)
    {
        uvi[0] = left;
        uvi[1] = top;
        uvi[2] = right;
        uvi[3] = bottom;
    }
    void SetUVi(int *uv) { SetUVi(uv[0], uv[1], uv[2], uv[3]); }
    void SetSquareRecti(int left, int top, int right, int bottom)
    {
        posi[LEFT_TOP][0] = left;
        posi[LEFT_TOP][1] = top;
        posi[LEFT_TOP][2] = 0xFFFF;
        posi[LEFT_TOP][3] = 1;
        posi[RIGHT_TOP][0] = right;
        posi[RIGHT_TOP][1] = top;
        posi[RIGHT_TOP][2] = 0xFFFF;
        posi[RIGHT_TOP][3] = 1;
        posi[LEFT_BOTTOM][0] = left;
        posi[LEFT_BOTTOM][1] = bottom;
        posi[LEFT_BOTTOM][2] = 0xFFFF;
        posi[LEFT_BOTTOM][3] = 1;
        posi[RIGHT_BOTTOM][0] = right;
        posi[RIGHT_BOTTOM][1] = bottom;
        posi[RIGHT_BOTTOM][2] = 0xFFFF;
        posi[RIGHT_BOTTOM][3] = 1;
    }
    void SetSquareRecti(const int *rect) { SetSquareRecti(rect[0], rect[1], rect[2], rect[3]); }
    void SetSquareXYWHi(const int *xywh)
    {
        int rect[4];
        XYWHToRect(rect, xywh, center);
        SetSquareRecti(rect);
    }
    void XYWHToRect(int *rect, const int *xywh, u32 center)
    {
        int w = xywh[2];
        int h = xywh[3];
        if (center & CENTER_X)
        {
            rect[0] = xywh[0] - w / 2;
            rect[2] = xywh[0] + w / 2;
        }
        else if (center & CENTER_RIGHT)
        {
            rect[0] = xywh[0] - w;
            rect[2] = xywh[0];
        }
        else
        {
            rect[0] = xywh[0];
            rect[2] = xywh[0] + w;
        }
        if (center & CENTER_Y)
        {
            rect[1] = xywh[1] - h / 2;
            rect[3] = xywh[1] + h / 2;
        }
        else if (center & CENTER_BOTTOM)
        {
            rect[1] = xywh[1] - h;
            rect[3] = xywh[1];
        }
        else
        {
            rect[1] = xywh[1];
            rect[3] = xywh[1] + h;
        }
    }
    /* 0 or -1 leaves the value as it is */
    void set_XYWHi(const int *xywh, const int *rgba, int priority, u32 center, int blendType)
    {
        if (center != 0xFFFFFFFF)
        {
            SetCenterXYWH(center);
        }
        if (priority != -1)
        {
            SetPriority(priority);
        }
        if (blendType != -1)
        {
            SetBlendType(blendType);
        }
        if (xywh)
        {
            SetSquareXYWHi(xywh);
        }
        if (rgba)
        {
            SetRgbai((int *)rgba);
        }
    }
    void SetRealTimeFlag(int flag) { realTimeFlag = flag; }
    VRAM_INFO *GetVramInfo() { return &Vinfo[texManager->getVinfoNo(texNo)]; }
    u32 GetTexNo() { return texNo; }
    cTexManager *GetTexManager() { return texManager; }

    u8 field_0xb0[0x44]; /* 0xB0: not used by any function */
    int uvi[4];              /* 0x0F4: left, top, right, bottom */
    IVEC posi[4];            /* 0x110: CORNER */
    IVEC rgbai;              /* 0x150 */
    VRAM_INFO *vramInfo;     /* 0x160 */
    u32 texNo;               /* 0x164: counted by texManager */
    int realTimeFlag;        /* 0x168: 1 = the texture that is sent anew for each picture */
    cTexManager *texManager; /* 0x16C */
    /* size 0x170 */
};

#endif
