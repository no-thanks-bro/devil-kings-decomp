#ifndef OTW_H
#define OTW_H

#include <new>
#include "types.h"

/* A DMA tag of a chain. */
struct tagVec
{
    u64 tag;
    u64 pad;
};

enum
{
    OT_NUM = 0x400,
    OT_FILTER_NUM = 8,
    OT_FILTER_MODEL = 6, /* the place of the models and the scenery in filter[] */
    OTID_NUM = 0x40,
    OTID_FILTER_NUM = 4
};

/* The ordering table: the packets of one frame, sorted by depth. */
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

/* The ordering tables, two of each: one is drawn while the other is filled. */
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
