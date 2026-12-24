#ifndef CPARTS_H
#define CPARTS_H

#include "vec.h"
#include "cYarare.h"

/* A piece of cloth that hangs on a joint. */
struct PEN_CLOTH
{
    u8 field_0x00[0x90];
};

/* A joint of a model: a tree of matrices. */
class cParts
{
public:
    cParts();
    virtual ~cParts();
    void Init();
    inline int getGMat2(); /* inline, not written yet */
    cYarare *getWMatUniq() { return &field_0x00; }
    void setParent(cParts *a) { parent = a; }
    cParts *getParent() const { return parent; }
    void setBlendSwitch(u16 a) { blendSwitch = a; }
    u16 getBlendSwitch() { return blendSwitch; }
    inline f32 (*getLMat2())[4]; /* inline, not written yet */
    inline f32 (*getWMat2())[4]; /* inline, not written yet */
    inline f32 (*get_oldLMat())[4]; /* inline, not written yet */
    inline f32 (*get_oldWMat())[4]; /* inline, not written yet */

    cYarare field_0x00;   /* 0x000 */
    f32 field_0x28;       /* 0x028 */
    u8 field_0x2c[0x4];   /* 0x02C */
    f32 field_0x30;       /* 0x030 */
    f32 field_0x34;       /* 0x034 */
    f32 field_0x38;       /* 0x038 */
    f32 field_0x3c;       /* 0x03C */
    u8 field_0x40[0xC0];  /* 0x040 */
    VEC pos;              /* 0x100 */
    VEC ang;              /* 0x110 */
    u8 field_0x120[0x20]; /* 0x120 */
    VEC field_0x140;      /* 0x140 ? */
    VEC field_0x150;      /* 0x150 ? */
    VEC field_0x160;      /* 0x160 ? */
    MTX field_0x170;      /* 0x170 */
    MTX field_0x1b0;      /* 0x1B0 */
    u8 field_0x1f0[0x2];  /* 0x1F0 */
    u16 blendSwitch;      /* 0x1F2 */
    cParts *child;        /* 0x1F4 */
    PEN_CLOTH *cloth;     /* 0x1F8 */
    cParts *parent;       /* 0x1FC */
    /* 0x200: virtual table */
    /* size 0x210 */
};

#endif
