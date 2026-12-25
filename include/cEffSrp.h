#ifndef CEFFSRP_H
#define CEFFSRP_H

#include "types.h"
#include "cEffEmi.h"
#include "vec.h"

struct ANM_TBL;
struct EMI_DATA;
class cEFF_COM;
class cObj;

struct EFF_UV
{
    f32 u;
    f32 v;
};

class cEFF_SRP : public cEFF_ANM
{
public:
    enum TAG_KIND
    {
        TAG_SRP = 0,
        TAG_TND = 1
    };
    /* moveType */
    enum
    {
        MOVE_SMOOTH = 0,      /* the smoothed trail of a moving point */
        MOVE_TRACE = 1,
        MOVE_TURN = 2,        /* rotates around its centre */
        MOVE_SHAKE = 3,       /* a shaking trail */
        MOVE_STRETCH = 4,     /* stretched between two points, shaking */
        MOVE_STRETCH_FAR = 5  /* the same, the far end follows a matrix of its own */
    };
    enum
    {
        LINK_MAX = 32,
        CALM = 16 /* from this link on, a shaking ribbon also stores its trail without the shaking */
    };

    cEFF_SRP *srpSet(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group, f32 *farPos, MTX *farMat);
    void srpInitTagTnd(EFF_TND_TAG *);
    void srpInitTagSrp(EFF_SRP_TAG *);
    void srpDel(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    void srpDisp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj);
    int move();
    void end();
    void srp_texture_up(cEFF_SRP *p, u32 step);
    void animation();
    void move_pos();
    void init_position();
    void init_position2();
    void init_common();
    int draw(u32 *, u32 *);
    int srp_3d_draw(cEFF_SRP *, u32 *, u32 *);
    int srp_3d_draw_tnd(cEFF_SRP *, u32 *, u32 *);
    int srp_3d_draw_no_tex(cEFF_SRP *, u32 *, u32 *);
    int srp_polyline_draw(cEFF_SRP *, u32 *, u32 *);
    int srp_polyline_draw_tnd(cEFF_SRP *, u32 *, u32 *);
    void srp3d00_init00(cEFF_SRP *);
    void srp3d00_move10(cEFF_SRP *);
    void srp3d00_end20(cEFF_SRP *);
    void srp3d_move_00_trace(cEFF_SRP *);
    void srp3d01_init00(cEFF_SRP *);
    void srp3d01_move10(cEFF_SRP *);
    void srp3d01_end20(cEFF_SRP *);
    void srp3d_move_01_trace(cEFF_SRP *);
    void srp3d02_init00(cEFF_SRP *);
    void srp3d02_move10(cEFF_SRP *);
    void srp3d02_end20(cEFF_SRP *);
    void srp3d_move_02_trace(cEFF_SRP *);
    void srp3d03_init00(cEFF_SRP *);
    void srp3d03_move10(cEFF_SRP *);
    void srp3d03_end20(cEFF_SRP *);
    void srp3d_move_03_trace(cEFF_SRP *);
    void srp3d04_init00(cEFF_SRP *);
    void srp3d04_move10(cEFF_SRP *);
    void srp3d04_end20(cEFF_SRP *);
    void srp3d_move_04_trace(cEFF_SRP *);
    void srp3d05_init00(cEFF_SRP *);
    void srp3d05_move10(cEFF_SRP *);
    void srp3d05_end20(cEFF_SRP *);
    void srp3d_move_05_trace(cEFF_SRP *);
    void srpli00_init00(cEFF_SRP *);
    void srpli00_move10(cEFF_SRP *);
    void srpli00_end20(cEFF_SRP *);
    void srpli_move_00_trace(cEFF_SRP *);
    virtual ~cEFF_SRP() {}
    u8 getTagKind() { return tagKind; }
    EFF_SRP_TAG *getSrpTag() { return srpTag; }
    EFF_TND_TAG *getTndTag() { return tndTag; }
    void clearTag() { srpTag = NULL; }

    ANM_TBL *anm;          /* 0x160 */
    u8 patNo;              /* 0x164: current frame of anm */
    u8 patTimer;           /* 0x165: frames until the next one */
    u8 patTime;            /* 0x166 */
    union
    {
        VEC link[LINK_MAX][2]; /* the two edges of the ribbon at each link, newest at linkNo */
        VEC line[LINK_MAX * 2]; /* EFF_DRAW_LINE_BAND: the centre line of the ribbon */
    } trace;               /* 0x170 */
    VEC farPos;            /* 0x570: the far end of a ribbon that is stretched between two points */
    VEC farPos2;           /* 0x580: its second edge */
    VEC farStartPos;       /* 0x590: the same before the parent matrix is applied */
    VEC farStartPos2;      /* 0x5A0 */
    VEC pos2;              /* 0x5B0: the second edge, pos is the first */
    EFF_UV uv[(LINK_MAX + 1) * 4]; /* 0x5C0: four vertices for each link */
    VEC startPos2;         /* 0x9E0: the initial position of the second edge, startPos is the first */
    cEFF_SRP *prev; /* 0x9F0 */
    cEFF_SRP *next; /* 0x9F4 */
    int flag;              /* 0x9F8: EFF_ON_SCREEN, EFF_FADED_IN */
    int timer;             /* 0x9FC: frames since the start */
    int linkNo;            /* 0xA00: the newest link */
    int field_0xa04;       /* 0xA04: only set to 0 */
    u8 followTime;         /* 0xA08: number of frames that it follows parentMat, FOLLOW_ALWAYS */
    u8 linkNum;            /* 0xA09 */
    u8 linkMask;           /* 0xA0A: linkNo wraps around after this value */
    u8 field_0xa0b[0x1];   /* 0xA0B: padding */
    MTX *farMat;           /* 0xA0C: the matrix that farStartPos follows, or NULL */
    f32 shakeSize;         /* 0xA10: amplitude of the shaking; EFF_DRAW_LINE_BAND: half its width */
    u8 linkMax;            /* 0xA14: number of links that fit in its packet */
    u8 tagKind;            /* 0xA15: TAG_KIND */
    u8 field_0xa16[0x2];   /* 0xA16: padding */
    union
    {
        EFF_SRP_TAG *srpTag;
        EFF_TND_TAG *tndTag;
    };                     /* 0xA18 */
    u8 field_0xa1c[0x4];   /* 0xA1C: padding */
    VEC center;            /* 0xA20: centre of the rotation */
    /* size 0xA30 */
};

#endif
