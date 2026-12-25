#ifndef CROOT_H
#define CROOT_H

#include "libc.h"
#include "types.h"

/* A graph of points on the ground; the shortest route between two points is found with Dijkstra's algorithm. The file
   contains offsets to its tables, RootOffsetToPhysicalAddress() turns them into addresses. */

/* A point from which a neighbouring block of the stage can be reached. */
struct BlockJump
{
    u8 direction; /* 0x00: cRoot::DIR_.., one bit each */
    u8 pointNo;   /* 0x01 */
};

struct RootPoint
{
    u16 x;            /* 0x00 */
    u16 z;            /* 0x02 */
    u8 linkNum;       /* 0x04 */
    u8 field_0x05;    /* 0x05: only set to 0 */
    u16 linkTop;      /* 0x06: index of its first link */
};

struct RootLink
{
    u8 pointNo;       /* 0x00: the point that the link leads to */
    u8 field_0x01;    /* 0x01: only set to 0 */
    u16 distance;     /* 0x02 */
};

struct RootHeader
{
    char id[4];           /* 0x00: "root" */
    f32 version;          /* 0x04 */
    u8 pointNum;          /* 0x08 */
    u8 blockJumpNum;      /* 0x09 */
    u16 linkNum;          /* 0x0A: number of links of all points; never read */
    BlockJump *blockJump; /* 0x0C: this and the next two members are offsets in the file */
    RootPoint *point;     /* 0x10 */
    RootLink *link;       /* 0x14 */
};

/* A file that contains several graphs. */
struct RootPack
{
    char id[4];          /* 0x00: "pkrt" */
    u8 num;              /* 0x04 */
    RootHeader *data[1]; /* 0x08: offsets in the file */
};

struct RootWork
{
    u32 field_0x00;    /* 0x00: only set to 0xFFFFFFFF */
    u32 field_0x04[8]; /* 0x04: only set to 0xFFFFFFFF */
};

struct Dijkstra_Node
{
    u16 distance;  /* 0x00: the shortest known distance from the start */
    u8 prevNo;     /* 0x02: the previous point on the route */
    int isFixed;   /* 0x04: distance is final */
};

struct Dijkstra_Work
{
    u8 num;              /* 0x00 */
    u8 fixedNum;         /* 0x01 */
    Dijkstra_Node *node; /* 0x04: one entry for each point */
    u8 *fixedNo;         /* 0x08: the points with a final distance, in the order in which they were finished */
};

class cRoot
{
public:
    enum
    {
        POINT_MAX = 0xFF,
        NO_POINT = 0xFF
    };
    enum /* the direction from one block of the stage to its neighbour; up = the previous row */
    {
        DIR_NONE = 0,
        DIR_UP = 1 << 0,
        DIR_DOWN = 1 << 1,
        DIR_RIGHT = 1 << 2,
        DIR_LEFT = 1 << 3,
        DIR_UP_RIGHT = 1 << 4,
        DIR_UP_LEFT = 1 << 5,
        DIR_DOWN_RIGHT = 1 << 6,
        DIR_DOWN_LEFT = 1 << 7
    };

    cRoot();
    ~cRoot();
    void UpdataScrollInfos_root();
    void init();
    int setStartRoot(u8 no);
    int setStartRoot(f32 *pos);
    int setRoot(void *data);
    int setRootPack(void *data, u8 no);
    int setEndRoot(u8 no);
    int setEndRoot2(u32 direction);
    int setEndRoot(f32 *pos);
    int getRootStepNum();
    int getRootPos(u8 stepNo, f32 *pos);
    int isExistPoint(u8 no);
    int isExistLink(u8 no, u8 linkNo);
    int isExistBlockJump(u8 no);
    int getHeader(RootHeader *header);
    int getBlockJump(u8 no, BlockJump *jump);
    int getPoint(u8 no, RootPoint *point);
    int getPointFromBlockJump(u8 no, RootPoint *point, u8 *pointNo);
    /* Stores the number of the point in pointNo; returns 0 if there is none. */
    u8 getPointFromNearPos(RootPoint *point, f32 *pos, u8 *pointNo);
    int getLink(u8 no, u8 linkNo, RootLink *link);
    u8 getBlockDirection(u8 from, u8 to);
    int getBlockDirection(f32 *from, f32 *to);
    void getRootBlock(u8 &next, u8 blockNo, u8 direction);

    RootHeader *header;   /* 0x000 */
    BlockJump *blockJump; /* 0x004 */
    RootPoint *point;     /* 0x008 */
    RootLink *link;       /* 0x00C */
    f32 field_0x10;       /* 0x010: not used */
    Dijkstra_Work work;   /* 0x014 */
    u8 startNo;           /* 0x020 */
    u8 endNo;             /* 0x021 */
    u8 rootStepNum;       /* 0x022 */
    u8 rootStep[POINT_MAX]; /* 0x023: the points of the route, from the end to the start */
    u8 blockNumX;         /* 0x122: number of blocks in a row of the stage */
    u8 blockNumZ;         /* 0x123 */
    f32 blockSize;        /* 0x124 */
};

void InitRootHeader(RootHeader *header);
void InitBlockJump(BlockJump *jump);
void InitRootPoint(RootPoint *point);
void InitRootLink(RootLink *link);
void InitRootWork(RootWork *work);
void Dijkstra_AllocWork(Dijkstra_Work *work);
void Dijkstra_InitWork(Dijkstra_Work *work);
void Dijkstra_FreeWork(Dijkstra_Work *work);
int IsRootData(void *data);
int IsRootPackData(void *data);
void RootOffsetToPhysicalAddress(void *data);
void pkRootOffsetToPhysicalAddress(void *data);
RootPack *GetRootInfoFromPackage(void *data);
void *GetRootDataFromPackage(void *data, u32 no);

/* GUESS: never called, but its string is contained in every file that includes this header. */
inline int isRootPackMark(const char *mark) { return strncmp(mark, "pkrt", 4) == 0; }

#endif
