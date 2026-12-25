#ifndef CEFFLINE_H
#define CEFFLINE_H

#include "types.h"
#include "cEffCom.h"
#include "vec.h"

struct EMI_DATA;
class cObj;

/* A thin trail behind a flying particle: a spark, a drop. */
class cEFF_LINE : public cEFF_COM
{
public:
    /* moveType */
    enum
    {
        MOVE_COMMON = 0,
        MOVE_GATHER = 1, /* moves towards its emitter */
        MOVE_FREE = 2    /* follows nothing and ignores the ground */
    };
    enum
    {
        TRAIL_MAX = 4
    };

    cEFF_LINE *lineSet(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group);
    void lineDel(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    void lineDisp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj);
    int move();
    void end();
    void common_move();
    void sat_move();
    void common_move2();
    void calc_pos();
    void com_init();
    void init_spd();
    void init_common();
    int draw(u32 *buf, u32 *end);
    int line_draw(cEFF_LINE *, u32 *, u32 *);
    virtual ~cEFF_LINE() {}

    cEFF_LINE *prev;        /* 0x160 */
    cEFF_LINE *next;        /* 0x164 */
    VEC trail[TRAIL_MAX];   /* 0x170: positions in the last frames, trailNo is the newest */
    VEC basePos;            /* 0x1B0: position of the emitter */
    u8 trailNo;             /* 0x1C0 */
    u8 pointNum;            /* 0x1C1: number of positions in trail that are drawn */
    u16 boundNum;           /* 0x1C2: number of contacts with the ground */
    int flag;               /* 0x1C4: EFF_ON_SCREEN */
    u8 followTime;          /* 0x1C8: number of frames that it follows parentMat, FOLLOW_ALWAYS */
    EFF_LINE_TAG *tagPtr;   /* 0x1CC */
    /* size 0x1D0 */
};

#endif
