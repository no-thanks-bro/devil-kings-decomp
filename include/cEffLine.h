#ifndef CEFFLINE_H
#define CEFFLINE_H

#include "types.h"
#include "cEffCom.h"
#include "vec.h"

struct EMI_DATA;
class cObj;

/* A thin line behind something that flies: a spark, a drop. */
class cEFF_LINE : public cEFF_COM
{
public:
    /* moveType */
    enum
    {
        MOVE_COMMON = 0,
        MOVE_GATHER = 1, /* goes to its emitter */
        MOVE_FREE = 2    /* follows nothing and touches no ground */
    };
    enum
    {
        TRAIL_MAX = 4
    };

    cEFF_LINE *lineSet(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void lineDel(u32, u32, MTX *, cObj *, s8);
    void lineDisp(u8, u32, u32, MTX *, cObj *);
    int move();
    void end();
    void common_move();
    void sat_move();
    void common_move2();
    void calc_pos();
    void com_init();
    void init_spd();
    void init_common();
    int draw(u32 *, u32 *);
    int line_draw(cEFF_LINE *, u32 *, u32 *);
    virtual ~cEFF_LINE() {}

    cEFF_LINE *prev;        /* 0x160 */
    cEFF_LINE *next;        /* 0x164 */
    u8 field_0x168[0x8];    /* 0x168 */
    VEC trail[TRAIL_MAX];   /* 0x170: where it was in the last frames, trailNo is the newest */
    VEC basePos;            /* 0x1B0: where its emitter is */
    u8 trailNo;             /* 0x1C0 */
    u8 pointNum;            /* 0x1C1: so many places of trail are drawn */
    u16 boundNum;           /* 0x1C2: how often it has touched the ground */
    int flag;               /* 0x1C4: EFF_ON_SCREEN */
    u8 followTime;          /* 0x1C8: so many frames it goes with parentMat, FOLLOW_ALWAYS */
    u8 field_0x1c9[0x3];    /* 0x1C9 */
    EFF_LINE_TAG *tagPtr;   /* 0x1CC */
    /* size 0x1D0 */
};

#endif
