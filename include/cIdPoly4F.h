#ifndef CIDPOLY4F_H
#define CIDPOLY4F_H

#include "cIdObject.h"

/* A square in one colour. */
class cIdPoly4F : public cIdObject
{
public:
    cIdPoly4F();
    cIdPoly4F(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot);
    virtual ~cIdPoly4F();
    virtual int Trans(u32 *packet, u32 *end);
    virtual int SetOT();
    virtual void getPoly(PolyData *data) const;
    virtual void setPoly(const PolyData *data);

    u8 field_0xb0[0x30]; /* 0xB0: not used by any function */
    /* size 0xE0 */
};

#endif
