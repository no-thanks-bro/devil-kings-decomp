#ifndef CSETEFF_H
#define CSETEFF_H

#include "types.h"
#include "vec.h"

/* One effect of the scenery, as stored in the file */
struct SEF_EFF_DATA
{
    u32 emiNo;   /* 0x00: cEFF_SYSTEM::emi_set() */
    u32 flag;    /* 0x04: SEF_FLAG */
    u16 blockNo; /* 0x08 */
    u32 frame;   /* 0x0C: frame for RoomBase::room_TimeEffect() */
    VEC pos;     /* 0x10 */
    VEC ang;     /* 0x20 */
}; /* size 0x30 */

/* The effects in one block of the scenery */
struct SEF_BLOCK_DATA
{
    u16 num;           /* 0x0 */
    SEF_EFF_DATA *eff; /* 0x4: the first one */
}; /* size 0x8 */

/* The effect file of a scenery; the effects follow the header. */
struct SEF_FILE
{
    u16 num; /* 0x00: number of effects; they are sorted by block */
    u8 field_0x02[0xE]; /* 0x02: not used */
}; /* size 0x10 */

/* The fixed effects of the scenery, such as fires. The effects of a block run while the block is near the camera. */
class cSetEff
{
public:
    enum
    {
        EFF_KIND_BLOCK = 150 /* the first effect kind of the blocks, one kind for each slot of drawBlock */
    };

    enum SEF_FLAG
    {
        SEF_NOT_SET = 0x2,       /* it never starts */
        SEF_TIMER_TOP = 0x100,   /* from here on the room starts it repeatedly, room_TimeEffect() */
        SEF_EVENT_TOP = 0x10000  /* from here on the room decides whether it starts, room_EventEffect() */
    };
    enum
    {
        BLOCK_LINE_NUM = 60, /* the scenery has 60 x 60 blocks */
        BLOCK_NUM = BLOCK_LINE_NUM * BLOCK_LINE_NUM,
        DRAW_BLOCK_MAX = 27,
        TIMER_MAX = 20
    };

    /* a block near the camera */
    struct DRAW_BLOCK
    {
        int blockNo; /* 0x0: -1 = none */
        int isDraw;  /* 0x4 */
    };

    cSetEff();
    ~cSetEff();
    void Initialize();
    void Release();
    /* Ends all the effects. */
    void clrSetEff();
    SEF_BLOCK_DATA *Get_SetEffData(u16 blockNo);
    u16 getBlockNo_pos(f32 x, f32 z);
    void FileRead();
    int ckEffDraw(int blockNo);
    void setEffMove();
    void check_TimerEffect(SEF_BLOCK_DATA *block);
    void del_TimerEffect(SEF_EFF_DATA *eff);
    void set_TimerEffect(SEF_EFF_DATA *eff);
    /* Ends the running effects; the next setEffMove() restarts them. */
    void reset_SetEffect();
    void reset_setBlockNo();

    u8 field_0x00[0xB0];                     /* 0x00: not used */
    u16 effNum;                              /* 0x0B0 */
    int field_0xb4[9];                       /* 0x0B4: GUESS: numbers of blocks, as in drawBlock; only set to -1 */
    int field_0xd8[9];                       /* 0x0D8: the same; only set to -1 */
    SEF_BLOCK_DATA *blockData;               /* 0x0FC: one entry for each block */
    SEF_EFF_DATA *effData;                   /* 0x100 */
    SEF_EFF_DATA *timerEff[TIMER_MAX];       /* 0x104 */
    DRAW_BLOCK drawBlock[DRAW_BLOCK_MAX][2]; /* 0x154: of the current and the previous frame, by Sys.bufferNo */
}; /* size 0x304 */

extern cSetEff cSEF; /* 0x617F40 */

#endif
