#ifndef CEFFESP_H
#define CEFFESP_H

#include "types.h"
#include "cEffEmi.h"
#include "vec.h"

struct ANM_TBL;
struct EMI_DATA;
class cObj;

class cEFF_ESP : public cEFF_ANM
{
public:
    /* moveType */
    enum
    {
        MOVE_COMMON = 0,
        MOVE_SHADOW = 1,      /* lies under obj */
        MOVE_TURN = 2,        /* turns around its emitter */
        MOVE_GATHER = 3,      /* goes to its emitter */
        MOVE_BLOCK = 4,       /* is there while the player is in the same block */
        MOVE_BOUND = 5,       /* jumps up from the ground */
        MOVE_HOMING = 6,      /* flies to obj */
        MOVE_SHADOW_HIT = 7   /* the same, at the height of the one who hit obj */
    };

    /* turnAxis, EMI_DATA::sizeRandAxis */
    enum
    {
        AXIS_X = 1,
        AXIS_Y = 2,
        AXIS_Z = 3,
        AXIS_ALL = 4
    };

    cEFF_ESP *espSet(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void espDel(u32, u32, MTX *, cObj *, s8);
    void espDisp(u8, u32, u32, MTX *, cObj *);
    int move();
    void end();
    void common_move();
    void esp_move06();
    void esp_move01();
    void esp_move07();
    void esp_move02();
    void esp_move03();
    void esp_move04();
    void esp_move05();
    void calc_pos();
    virtual void animation();
    void com_init();
    void init_spd();
    void init_common();
    int draw(u32 *, u32 *);
    int sprite_draw(cEFF_ESP *, u32 *, u32 *);
    int poly2d_draw(cEFF_ESP *, u32 *, u32 *);
    int poly3d_bunkatu_draw(cEFF_ESP *, u32 *, u32 *);
    int poly3d_draw(cEFF_ESP *, u32 *, u32 *);
    int polyline_draw(cEFF_ESP *, u32 *, u32 *);
    int poly2d_blur_draw(cEFF_ESP *, u32 *, u32 *);
    int poly3d_blur_draw(cEFF_ESP *, u32 *, u32 *);
    cEFF_ESP() {}
    virtual ~cEFF_ESP() {}
    void setTagPtr(EFF_ESP_3D_TAG *a) { tagPtr = a; }
    EFF_ESP_3D_TAG *getTagPtr() { return tagPtr; }

    ANM_TBL *anm;          /* 0x160 */
    u8 patNo;              /* 0x164: which picture of anm */
    u8 patTimer;           /* 0x165: until the next one */
    u8 patTime;            /* 0x166 */
    VEC basePos;           /* 0x170: where its emitter is */
    MTX lastMat;           /* 0x180: the directions of parentMat when followTime was over */
    cEFF_ESP *prev;        /* 0x1C0 */
    cEFF_ESP *next;        /* 0x1C4 */
    int flag;              /* 0x1C8: EFF_ON_SCREEN, EFF_FADED_IN */
    f32 sizeSpd;           /* 0x1CC: width and height grow by it in each frame */
    f32 widthSpd;          /* 0x1D0: the width alone */
    f32 heightSpd;         /* 0x1D4: the height alone */
    f32 rotSpd;            /* 0x1D8: it turns by so much in each frame, around turnAxis */
    f32 width;             /* 0x1DC */
    f32 height;            /* 0x1E0 */
    u8 growWait;           /* 0x1E4: frames until it begins to grow */
    u8 followTime;         /* 0x1E5: so many frames it goes with parentMat, FOLLOW_ALWAYS */
    u16 boundNum;          /* 0x1E6: how often it has touched the ground */
    f32 scale;             /* 0x1E8 */
    EFF_ESP_3D_TAG *tagPtr; /* 0x1EC: its packets */
    /* size 0x1F0 or more */
};

#endif
