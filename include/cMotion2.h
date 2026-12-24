#ifndef CMOTION2_H
#define CMOTION2_H

#include "types.h"
#include "cSequence.h"
#include "vec.h"

struct MtnPartsFrameData;
struct _MotionBody;
class cObj;
class cParts;

enum MOTION_HALF
{
    MOTION_HALF_0
};

struct MtnPartsFrameData
{
    VEC field_0x00; /* 0x000 ? */
    /* size 0x10 or more */
};

struct _Motion
{
    int field_0x00; /* 0x000 */
    void *field_0x04;   /* 0x004 ? */
    s8 field_0x08;      /* 0x008 */
    u8 field_0x09[0x3]; /* 0x009 */
    int field_0x0c;     /* 0x00C */
    void *field_0x10;   /* 0x010 ? */
    /* size 0x14 or more */
};

struct _MotionBody
{
    int field_0x00; /* 0x000 ? */
    int field_0x04;     /* 0x004 ? */
    u8 field_0x08;      /* 0x008 ? */
    u8 field_0x09[0x3]; /* 0x009 */
    int field_0x0c;     /* 0x00C ? */
    int field_0x10;     /* 0x010 ? */
    /* size 0x14 or more */
};

class cMotion2
{
public:
    cMotion2();
    ~cMotion2();
    void initWorks_normal(f32, MOTION_HALF, bool);
    void initWorks_reverse(f32, MOTION_HALF, bool);
    void initWorks(f32, MOTION_HALF, bool);
    void initFlags(MOTION_HALF);
    void initMoveWorks0();
    void initMoveWorks_normal(f32, bool);
    static void initMoveWorks_reverse(f32, bool);
    void initMoveWorks(f32, bool);
    void initLoopWork(MOTION_HALF);
    void initBlendWork(f32, f32, MOTION_HALF);
    void initSequenceWork(f32, MOTION_HALF);
    void initSequenceWork_Loop(MOTION_HALF);
    void setNotMatrixBlend(int);
    void setNoMotionParts();
    void initPartsBlendSwitch();
    void init(cObj *, void *);
    int getPackedMotion(void *, u8, u8 *);
    int isExistMotion(void *, u8);
    int getPartsBitTable(_Motion *);
    void getPartsInfo(void *, _MotionBody *);
    int liner_normal(MtnPartsFrameData *, u16 *, u16, u16, f32, u32, f32 *);
    int liner_reverse(MtnPartsFrameData *, u16 *, u16, u16, f32, u32, f32 *);
    int liner(MtnPartsFrameData *, u16 *, u16, u16, f32, u32, f32 *);
    int liner2(s8, f32, _Motion *, u32, f32 *, f32 *);
    int GetPartsMotion(cParts *, int, f32, f32 *, f32 *, MOTION_HALF);
    void updateLocalMatrix(f32, u16, MOTION_HALF);
    void _getNullMove(f32, u16, f32 *, f32 *);
    void updateNullPartsMatrix(f32 *, f32 *);
    void getNullMove(f32 *, f32 *, bool);
    int addNullMove(f32 *, f32 *);
    int isBlendNow(MOTION_HALF);
    int blendQ(MOTION_HALF);
    void saveLocalMatrix();
    void saveNullLocalMatrix();
    void setMotion(void *, u8, void *, u8, void *, u8, f32, f32, u16);
    void setMotionHalf(void *, u8, void *, u8, f32, f32, u16, MOTION_HALF);
    void setMotion2_normal(void *, void *, void *, f32, f32, u16, MOTION_HALF);
    void setMotion2_reverse(void *, void *, void *, f32, f32, u16, MOTION_HALF);
    void setMotion2(void *, void *, void *, f32, f32, u16, MOTION_HALF);
    int moveMotion_normal(MOTION_HALF);
    int moveMotion_reverse(MOTION_HALF);
    int moveMotion();
    int stopMoveMotion();
    void blendMotion();

    cSequence field_0x00; /* 0x000 */
    cSequence field_0x18; /* 0x018 */
    s8 field_0x30;        /* 0x030 ? */
    u8 field_0x31[0x3];   /* 0x031 */
    cParts *field_0x34;   /* 0x034 */
    int field_0x38;       /* 0x038 ? */
    int field_0x3c;       /* 0x03C ? */
    int field_0x40;       /* 0x040 */
    int field_0x44;       /* 0x044 */
    int field_0x48;       /* 0x048 ? */
    u8 field_0x4c[0x2C];  /* 0x04C */
    u16 field_0x78[32];   /* 0x078 ? */
    cParts *field_0xb8;   /* 0x0B8 */
    u16 field_0xbc;       /* 0x0BC ? */
    u16 field_0xbe;       /* 0x0BE ? */
    int field_0xc0;       /* 0x0C0 */
    _Motion field_0xc4;   /* 0x0C4 */
    f32 field_0xd8;       /* 0x0D8 */
    f32 field_0xdc;       /* 0x0DC */
    f32 field_0xe0;       /* 0x0E0 */
    int field_0xe4;       /* 0x0E4 ? */
    int field_0xe8;       /* 0x0E8 ? */
    int field_0xec;       /* 0x0EC ? */
    f32 field_0xf0;       /* 0x0F0 ? */
    f32 field_0xf4;       /* 0x0F4 ? */
    u16 field_0xf8;       /* 0x0F8 */
    u8 field_0xfa[0x2];   /* 0x0FA */
    int field_0xfc;       /* 0x0FC */
    int field_0x100;      /* 0x100 ? */
    u32 field_0x104;      /* 0x104 */
    u8 field_0x108[0x4];  /* 0x108 */
    int field_0x10c;      /* 0x10C ? */
    int field_0x110;      /* 0x110 */
    void *field_0x114;    /* 0x114 */
    u8 field_0x118;       /* 0x118 ? */
    u8 field_0x119[0x3];  /* 0x119 */
    int field_0x11c;      /* 0x11C ? */
    int field_0x120;      /* 0x120 ? */
    f32 field_0x124;      /* 0x124 ? */
    f32 field_0x128;      /* 0x128 ? */
    f32 field_0x12c;      /* 0x12C ? */
    int field_0x130;      /* 0x130 */
    u16 field_0x134;      /* 0x134 ? */
    u8 field_0x136[0xE];  /* 0x136 */
    u16 field_0x144;      /* 0x144 */
    u8 field_0x146[0x2];  /* 0x146 */
    int field_0x148;      /* 0x148 */
    int field_0x14c;      /* 0x14C ? */
    int field_0x150;      /* 0x150 ? */
    u8 field_0x154[0x4];  /* 0x154 */
    int field_0x158;      /* 0x158 ? */
    u8 field_0x15c[0x4];  /* 0x15C */
    f32 field_0x160;      /* 0x160 */
    u8 field_0x164[0x8];  /* 0x164 */
    f32 field_0x16c;      /* 0x16C ? */
    f32 field_0x170;      /* 0x170 */
    u8 field_0x174[0xC];  /* 0x174 */
    f32 field_0x180;      /* 0x180 */
    u8 field_0x184[0x8];  /* 0x184 */
    f32 field_0x18c;      /* 0x18C */
    f32 field_0x190;      /* 0x190 */
    f32 field_0x194;      /* 0x194 ? */
    f32 field_0x198;      /* 0x198 ? */
    u8 field_0x19c[0x4];  /* 0x19C */
    f32 field_0x1a0;      /* 0x1A0 */
    u8 field_0x1a4[0x8];  /* 0x1A4 */
    f32 field_0x1ac;      /* 0x1AC */
    cObj *field_0x1b0;    /* 0x1B0 ? */
    cParts *field_0x1b4;  /* 0x1B4 */
    int field_0x1b8;      /* 0x1B8 */
    u8 field_0x1bc[0x4];  /* 0x1BC */
    VEC field_0x1c0;      /* 0x1C0 ? */
    int field_0x1d0;      /* 0x1D0 */
    /* size 0x1E0 or more */
};

void MtnJointElementOffsetToPhysicalAddress(void *);
void MtnOffsetToPhysicalAddress(void *);
void pkMtnALLOffsetToPhysicalAddress(void *);

#endif
