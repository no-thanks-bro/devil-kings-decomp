#ifndef CPARTS_H
#define CPARTS_H

#include "vec.h"
#include "global.h"

/* The end of a joint that hangs and swings, such as cloth or hair (cCloth.cpp). */
struct PEN_CLOTH
{
    VEC dir;             /* 0x00: from the joint to its end, seen from the joint */
    VEC axis;            /* 0x10: the same with the length 1 */
    f32 nearLength[4];   /* 0x20: half the way to each of the neighbours */
    VEC speed;           /* 0x30 */
    VEC pos;             /* 0x40: the end in the world */
    VEC oldPos;          /* 0x50 */
    f32 length;          /* 0x60 */
    u8 field_0x64[0x2C]; /* 0x64: not used */
    /* size 0x90 */
};

/* A joint of a model: a tree of matrices. What is drawn stands twice, for the picture that is made now and for the one
   before it (Sys.bufferNo). */
class cParts
{
public:
    cParts();
    virtual ~cParts();
    void Init();
    f32 (*getGMat2())[4] { return modelMat; }
    f32 (*getWMatUniq())[4] { return worldMat[0]; }
    void setParent(cParts *parent_) { parent = parent_; }
    cParts *getParent() const { return parent; }
    void setBlendSwitch(u16 blendSwitch_) { blendSwitch = blendSwitch_; }
    u16 getBlendSwitch() { return blendSwitch; }
    /* FAKE: the static constants. The game calls these four everywhere, although they stand in the class; the compiler does
       that for an inline function with a static variable, and only a constant leaves no trace in the data. */
    f32 (*getLMat2())[4]
    {
        static const u32 LAST = 1;
        return localMat[Sys.bufferNo];
    }
    f32 (*getWMat2())[4]
    {
        static const u32 LAST = 1;
        return worldMat[Sys.bufferNo];
    }
    f32 (*get_oldLMat())[4]
    {
        static const u32 LAST = 1;
        return localMat[Sys.bufferNo ^ LAST];
    }
    f32 (*get_oldWMat())[4]
    {
        static const u32 LAST = 1;
        return worldMat[Sys.bufferNo ^ LAST];
    }

    MTX worldMat[2];      /* 0x000 */
    MTX localMat[2];      /* 0x080: from this joint to its parent */
    VEC pos;              /* 0x100 */
    VEC ang;              /* 0x110 */
    VEC scale;            /* 0x120 */
    MTX modelMat;         /* 0x130: from this joint to the model */
    MTX bindMat;          /* 0x170: undoes the pose in which the model was built */
    MTX skinMat;          /* 0x1B0: modelMat with bindMat, for the vertices */
    u8 field_0x1f0[0x2];  /* 0x1F0: not used */
    u16 blendSwitch;      /* 0x1F2 */
    cParts *child;        /* 0x1F4: the next joint in the list of the model */
    PEN_CLOTH *cloth;     /* 0x1F8 */
    cParts *parent;       /* 0x1FC */
    /* 0x200: virtual table */
    /* size 0x210 */
};

#endif
