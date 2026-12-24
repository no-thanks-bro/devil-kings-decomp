#ifndef CROOT_H
#define CROOT_H

#include "libc.h"
#include "types.h"

struct BlockJump;
struct RootHeader;
struct RootLink;
struct RootPoint;

struct BlockJump
{
    u8 field_0x00; /* 0x000 ? */
    u8 field_0x01;      /* 0x001 ? */
    u8 field_0x02[0x2]; /* 0x002 */
    /* size 0x4 or more */
};

struct Dijkstra_Work
{
    u8 field_0x00; /* 0x000 ? */
    u8 field_0x01;      /* 0x001 */
    u8 field_0x02[0x2]; /* 0x002 */
    int field_0x04;     /* 0x004 ? */
    int field_0x08;     /* 0x008 ? */
    /* size 0xC or more */
};

struct RootHeader
{
    u8 field_0x00; /* 0x000 ? */
    u8 field_0x01;      /* 0x001 ? */
    u8 field_0x02;      /* 0x002 ? */
    u8 field_0x03;      /* 0x003 ? */
    f32 field_0x04;     /* 0x004 ? */
    u8 field_0x08;      /* 0x008 ? */
    u8 field_0x09;      /* 0x009 ? */
    u16 field_0x0a;     /* 0x00A ? */
    int field_0x0c;     /* 0x00C ? */
    int field_0x10;     /* 0x010 ? */
    int field_0x14;     /* 0x014 ? */
    u8 field_0x18[0x8]; /* 0x018 */
    /* size 0x20 or more */
};

struct RootLink
{
    u8 field_0x00; /* 0x000 ? */
    u8 field_0x01;      /* 0x001 ? */
    u16 field_0x02;     /* 0x002 ? */
    u8 field_0x04[0x4]; /* 0x004 */
    /* size 0x8 or more */
};

struct RootPoint
{
    u16 field_0x00; /* 0x000 ? */
    u16 field_0x02;     /* 0x002 ? */
    u8 field_0x04;      /* 0x004 ? */
    u8 field_0x05;      /* 0x005 ? */
    u8 field_0x06[0xA]; /* 0x006 */
    /* size 0x10 or more */
};

struct RootWork
{
    int field_0x00; /* 0x000 ? */
    u8 field_0x04[0x1C]; /* 0x004 */
    int field_0x20;      /* 0x020 ? */
    /* size 0x24 or more */
};

class cRoot
{
public:
    cRoot();
    ~cRoot();
    void UpdataScrollInfos_root();
    void init();
    int setStartRoot(u8);
    void setStartRoot(f32 *); /* return type ? */
    int setRoot(void *);
    int setRootPack(void *, u8);
    int setEndRoot(u8);
    int setEndRoot2(u32);
    void setEndRoot(f32 *); /* return type ? */
    int getRootStepNum();
    int getRootPos(u8, f32 *);
    int isExistPoint(u8);
    int isExistLink(u8, u8);
    int isExistBlockJump(u8);
    int getHeader(RootHeader *);
    int getBlockJump(u8, BlockJump *);
    int getPoint(u8, RootPoint *);
    int getPointFromBlockJump(u8, RootPoint *, u8 *);
    int getPointFromNearPos(RootPoint *, f32 *, u8 *);
    int getLink(u8, u8, RootLink *);
    u8 getBlockDirection(u8, u8);
    void getBlockDirection(f32 *, f32 *); /* return type ? */
    void getRootBlock(u8 &, u8, u8);

    void *field_0x00;         /* 0x000 */
    f32 field_0x04;           /* 0x004 ? */
    int field_0x08;           /* 0x008 */
    int field_0x0c;           /* 0x00C */
    f32 field_0x10;           /* 0x010 */
    Dijkstra_Work field_0x14; /* 0x014 */
    u8 field_0x20;            /* 0x020 ? */
    u8 field_0x21;            /* 0x021 */
    u8 rootStepNum;           /* 0x022 */
    u8 field_0x23;            /* 0x023 */
    u16 field_0x24;           /* 0x024 ? */
    u16 field_0x26;           /* 0x026 ? */
    f32 field_0x28;           /* 0x028 */
    f32 field_0x2c;           /* 0x02C */
    int field_0x30;           /* 0x030 ? */
    u8 field_0x34[0xC];       /* 0x034 */
    int field_0x40;           /* 0x040 ? */
    u8 field_0x44[0xDE];      /* 0x044 */
    u8 blockNumX;             /* 0x122: how many blocks lie side by side */
    u8 field_0x123;           /* 0x123 ? */
    f32 blockSize;            /* 0x124 */
    /* size 0x128 or more */
};

void InitRootHeader(RootHeader *);
void InitBlockJump(BlockJump *);
void InitRootPoint(RootPoint *);
void InitRootLink(RootLink *);
void InitRootWork(RootWork *);
void Dijkstra_AllocWork(Dijkstra_Work *);
void Dijkstra_InitWork(Dijkstra_Work *);
void Dijkstra_FreeWork(Dijkstra_Work *);
int IsRootData(void *);
int IsRootPackData(void *);
void RootOffsetToPhysicalAddress(void *);
void pkRootOffsetToPhysicalAddress(void *);
int GetRootInfoFromPackage(void *);
int GetRootDataFromPackage(void *, u32);

/* GUESS: nothing calls it, but its text stands in every file that includes this header. */
inline int isRootPackMark(const char *mark) { return strncmp(mark, "pkrt", 4) == 0; }

#endif
