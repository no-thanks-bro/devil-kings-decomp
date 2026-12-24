#ifndef CPARTS_H
#define CPARTS_H

#include "vec.h"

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
    f32 (*getWMatUniq())[4] { return world; }
    void setParent(cParts *a) { parent = a; }
    cParts *getParent() const { return parent; }
    void setBlendSwitch(u16 a) { blendSwitch = a; }
    u16 getBlendSwitch() { return blendSwitch; }
    inline f32 (*getLMat2())[4]; /* inline, not written yet */
    inline f32 (*getWMat2())[4]; /* inline, not written yet */
    inline f32 (*get_oldLMat())[4]; /* inline, not written yet */
    inline f32 (*get_oldWMat())[4]; /* inline, not written yet */

    MTX world;            /* 0x000: its place in the world */
    u8 field_0x40[0xC0];  /* 0x040 */
    VEC pos;              /* 0x100 */
    VEC ang;              /* 0x110 */
    VEC scale;            /* 0x120 */
    u8 field_0x130[0x10]; /* 0x130 */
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
