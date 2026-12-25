#ifndef CIDPOLY4G_H
#define CIDPOLY4G_H

#include "cIdObject.h"

/* A quad with a colour for each vertex: rgba is the upper left one. */
class cIdPoly4G : public cIdObject
{
public:
    cIdPoly4G();
    cIdPoly4G(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot);
    virtual ~cIdPoly4G();
    void SetRgba1(const f32 *rgba);
    void SetRgba2(const f32 *rgba);
    void SetRgba3(const f32 *rgba);
    virtual int Trans(u32 *packet, u32 *end);
    virtual int SetOT();
    virtual void getPoly(PolyData *data) const;
    virtual void setPoly(const PolyData *data);

    u8 field_0xb0[0x40]; /* 0xB0: not used */
    VEC rgba1; /* 0x0F0: lower right */
    VEC rgba2; /* 0x100: upper right */
    VEC rgba3; /* 0x110: lower left */
    /* size 0x120 */
};

#endif
