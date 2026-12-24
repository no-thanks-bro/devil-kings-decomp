#ifndef CTITLE_H
#define CTITLE_H

#include "types.h"
#include "cIdBase.h"
#include "cIdPoly4FTM.h"

class cIdObject;
class cIdPoly4FT;

/* The title and its menu. */
class cTitle : public cIdBase
{
public:
    cTitle();
    virtual ~cTitle();
    virtual int execute();
    virtual void init();
    virtual void main();
    virtual void release();
    void move();
    virtual void toRelease() { field_0x530 = 2; }

    int field_0x530;         /* 0x530 ? */
    int field_0x534;         /* 0x534 */
    u8 field_0x538[0x8];     /* 0x538 */
    cIdPoly4FTM field_0x540; /* 0x540 */
    cIdPoly4FT *field_0x660; /* 0x660 */
    cIdPoly4FT *field_0x664; /* 0x664 */
    cIdPoly4FT *field_0x668; /* 0x668 */
    cIdPoly4FT *field_0x66c; /* 0x66C */
    cIdPoly4FT *field_0x670; /* 0x670 */
    cIdPoly4FT *field_0x674; /* 0x674 */
    cIdPoly4FT *field_0x678; /* 0x678 */
    cIdPoly4FT *field_0x67c; /* 0x67C */
    cIdPoly4FT *field_0x680; /* 0x680 */
    cIdPoly4FT *field_0x684; /* 0x684 */
    cIdPoly4FT *field_0x688; /* 0x688 */
    cIdPoly4FT *field_0x68c; /* 0x68C */
    cIdPoly4FT *field_0x690; /* 0x690 */
    cIdPoly4FT *field_0x694; /* 0x694 */
    cIdPoly4FT *field_0x698; /* 0x698 */
    cIdPoly4FT *field_0x69c; /* 0x69C */
    cIdPoly4FT *field_0x6a0; /* 0x6A0 */
    cIdPoly4FT *field_0x6a4; /* 0x6A4 */
    cIdPoly4FT *field_0x6a8; /* 0x6A8 */
    cIdPoly4FT *field_0x6ac; /* 0x6AC */
    cIdPoly4FT *field_0x6b0; /* 0x6B0 */
    cIdPoly4FT *field_0x6b4; /* 0x6B4 */
    cIdPoly4FT *field_0x6b8; /* 0x6B8 */
    cIdObject *field_0x6bc;  /* 0x6BC */
    cIdObject *field_0x6c0;  /* 0x6C0 */
    int field_0x6c4;         /* 0x6C4 ? */
    f32 field_0x6c8;         /* 0x6C8 ? */
    u8 field_0x6cc[0x4];     /* 0x6CC */
    f32 field_0x6d0;         /* 0x6D0 */
    f32 field_0x6d4;         /* 0x6D4 ? */
    f32 field_0x6d8;         /* 0x6D8 ? */
    f32 field_0x6dc;         /* 0x6DC ? */
    f32 field_0x6e0;         /* 0x6E0 ? */
    u8 field_0x6e4[0xC];     /* 0x6E4 */
    f32 field_0x6f0;         /* 0x6F0 */
    f32 field_0x6f4;         /* 0x6F4 ? */
    f32 field_0x6f8;         /* 0x6F8 ? */
    f32 field_0x6fc;         /* 0x6FC ? */
    f32 field_0x700;         /* 0x700 ? */
    u8 field_0x704[0xC];     /* 0x704 */
    f32 field_0x710;         /* 0x710 */
    f32 field_0x714;         /* 0x714 ? */
    f32 field_0x718;         /* 0x718 ? */
    f32 field_0x71c;         /* 0x71C ? */
    f32 field_0x720;         /* 0x720 ? */
    u8 field_0x724[0xC];     /* 0x724 */
    f32 field_0x730;         /* 0x730 */
    int field_0x734;         /* 0x734 ? */
    f32 field_0x738;         /* 0x738 ? */
    f32 field_0x73c;         /* 0x73C ? */
    f32 field_0x740;         /* 0x740 */
    int field_0x744;         /* 0x744 ? */
    f32 field_0x748;         /* 0x748 ? */
    f32 field_0x74c;         /* 0x74C ? */
    f32 field_0x750;         /* 0x750 */
    int field_0x754;         /* 0x754 ? */
    f32 field_0x758;         /* 0x758 ? */
    f32 field_0x75c;         /* 0x75C ? */
    int field_0x760;         /* 0x760 ? */
    int field_0x764;         /* 0x764 ? */
    int field_0x768;         /* 0x768 */
    int field_0x76c;         /* 0x76C ? */
    /* size 0x770 */
};

#endif
