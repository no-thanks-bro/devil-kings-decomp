#ifndef OTW_H
#define OTW_H

#include <new>
#include "types.h"

/* One tag of a chain for the DMA controller. */
struct tagVec
{
    u64 tag;
    u64 pad;
};

enum
{
    OT_NUM = 0x400,
    OT_FILTER_NUM = 8,
    OTID_NUM = 0x40,
    OTID_FILTER_NUM = 4
};

/* The order in which the packets of one picture are drawn. */
struct OT_WORK
{
    tagVec ot[OT_NUM];
    tagVec filter[OT_FILTER_NUM]; /* drawn over ot */
    tagVec end;
};

/* The same for the menus and displays. */
struct OTID_WORK
{
    tagVec ot[OTID_NUM];
    tagVec filter[OTID_FILTER_NUM];
    tagVec end;
};

/* The tables, each one twice: one is drawn while the other is filled. */
class classOTW_TAG
{
public:
    classOTW_TAG() {}
    ~classOTW_TAG() {}
    void initializeGame();
    void initialize();
    void initializeID();
    void draw_ot();
    void draw_otID();
    void draw_otID2();
    void set_ot0(u32 *first, u32 *last, u32 pri);
    void set_fil_ot(u32 *first, u32 *last, u32 pri);
    void set_ot_id(u32 *first, u32 *last, u32 pri);

private:
    OT_WORK work[2];     /* 0x0000 */
    OTID_WORK workID[2]; /* 0x8120 */
};

extern classOTW_TAG cOtw_tag;

#endif
