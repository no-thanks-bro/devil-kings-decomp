#ifndef CEFFPAR_H
#define CEFFPAR_H

#include "types.h"
#include "cEffCom.h"
#include "cEffEsp.h"
#include "vec.h"

struct EMI_DATA;
struct EMI_HEAD;
class cObj;

/* The head of a packet without a texture. */
struct PAR_POINT_HEAD
{
    QWORD dmaTag;       /* 0x00 */
    u64 regTag[2];      /* 0x10 */
    sceGifPackAd zbuf;  /* 0x20 */
    sceGifPackAd test;  /* 0x30 */
    sceGifPackAd alpha; /* 0x40 */
    u64 polyTag[2];     /* 0x50 */
};

/* The head of a packet with a texture. Not EFF_PACKET_HEAD: TEST stands in front of TEX0. */
struct PAR_PACKET_HEAD
{
    QWORD dmaTag;         /* 0x00 */
    u64 regTag[2];        /* 0x10 */
    sceGifPackAd texclut; /* 0x20 */
    sceGifPackAd zbuf;    /* 0x30 */
    sceGifPackAd clamp;   /* 0x40 */
    sceGifPackAd tex1;    /* 0x50 */
    sceGifPackAd test;    /* 0x60 */
    sceGifPackAd tex0;    /* 0x70 */
    sceGifPackAd alpha;   /* 0x80 */
    u64 polyTag[2];       /* 0x90 */
};

/* Many small pieces around the camera, in one packet: sparks, rain. */
class cEFF_PAR : public cEFF_ESP
{
public:
    /* moveType */
    enum
    {
        MOVE_FIRE_FLOOR = 0xF8,  /* as the common one, but at baseHeight, not at the height of the camera */
        MOVE_FIRE_WORLD = 0xFB,  /* a spark stays where it is when the camera moves */
        MOVE_FIRE_POINT = 0xFC,  /* the same, one point for each spark */
        MOVE_AME3 = 0xFD,        /* rain that falls aslant */
        MOVE_AME2 = 0xFE,        /* the same as MOVE_AME */
        MOVE_AME = 0xFF          /* rain */
    };
    enum
    {
        FIRE_GROUP_MAX = 9,
        FIRE_PIECE_MAX = 8,
        FIRE_LAYER_MAX = 2,
        AME_GROUP_MAX = 24,
        AME_PIECE_MAX = 2,
        AME_LAYER_MAX = 5,
        SPLASH_MAX = 15
    };
    /* parFlag */
    enum
    {
        PAR_READY = 0x1,
        PAR_ONCE = 0x2   /* GUESS: a piece that leaves the picture does not come back */
    };
    /* tagFIRE_WK::flag and tagAME_WK::flag */
    enum
    {
        PIECE_SHOW = 0x1,     /* it was outside of the picture once: a new one does not appear in the middle of it */
        PIECE_USE = 0x4,
        PIECE_FADED_IN = 0x20 /* alphaMax is reached */
    };

    /* A spark. */
    struct tagFIRE_WK
    {
        VEC color;           /* 0x00 */
        VEC colorMul;        /* 0x10 */
        f32 spd[3];          /* 0x20 */
        f32 pos[3];          /* 0x2C */
        f32 alphaMax;        /* 0x38: where the fading in ends */
        f32 alphaMulOut;     /* 0x3C: colorMul for the alpha when fadeInTime is over */
        u8 flag;             /* 0x40 */
        u8 patNo;            /* 0x41 */
        u8 field_0x42[0x2];  /* 0x42: not used */
        s16 patTimer;        /* 0x44 */
        u8 fadeInTime;       /* 0x46 */
        u8 field_0x47[0x9];  /* 0x47: padding */
        /* size 0x50 */
    };

    /* A drop of rain. */
    struct tagAME_WK
    {
        VEC pos;             /* 0x00 */
        f32 spd[3];          /* 0x10 */
        s16 startPos[3];     /* 0x1C */
        u8 flag;             /* 0x22 */
        u8 field_0x23[0xD];  /* 0x23: padding */
        /* size 0x30 */
    };

    cEFF_PAR *parSet(u32 no, u16 coreFlg, u16 kind, u8 group);
    void parDel(u32 no, u32 kind, cObj *obj, s8 time);
    void parDisp(u8 on, u32 no, u32 kind);
    int move();
    int par_animation(tagFIRE_WK *p);
    void fire_move(cEFF_PAR *);
    void fire_init();
    void fire_main_move();
    int draw(u32 *buf, u32 *end);
    int fire_draw(u32 *buf, u32 *end);
    int fire_draw_sprite(u32 *buf, u32 *end);
    void ame_move(cEFF_PAR *);
    void ame_move2(cEFF_PAR *);
    void ame_move3(cEFF_PAR *);
    void ame_init();
    void ame_init2();
    void ame_init3();
    void ame_main_move();
    int ame_draw(u32 *buf, u32 *end);
    virtual ~cEFF_PAR() {}

    u8 field_0x1f0[0x4];   /* 0x1F0: not used */
    u8 parFlag;            /* 0x1F4 */
    u8 field_0x1f5[0x3];   /* 0x1F5: padding */
    cEFF_PAR *prev;        /* 0x1F8 */
    cEFF_PAR *next;        /* 0x1FC */
    EMI_HEAD *head;        /* 0x200 */
    EMI_DATA *headData;    /* 0x204: the first one of head */
    u8 field_0x208[0x8];   /* 0x208: padding */
    union
    {
        tagFIRE_WK fire[FIRE_GROUP_MAX][FIRE_PIECE_MAX][FIRE_LAYER_MAX];
        tagAME_WK ame[AME_GROUP_MAX][AME_PIECE_MAX][AME_LAYER_MAX];
    } wk;                  /* 0x210 */
    MTX camMat;            /* 0x2F10: where the camera is, and its angle around the height */
    VEC camPos;            /* 0x2F50: under the camera when the effect began */
    int field_0x2f60[3];   /* 0x2F60: only set to 0 */
    int timer;             /* 0x2F6C: frames since the beginning */
    f32 timerF;            /* 0x2F70: the same */
    int groupNum;          /* 0x2F74: so many of wk are used */
    int pieceNum;          /* 0x2F78 */
    int layerNum;          /* 0x2F7C */
    int field_0x2f80;      /* 0x2F80: only set to 0 */
    u16 withCamera;        /* 0x2F84: the pieces go with the camera */
    u16 fixHeight;         /* 0x2F86: baseHeight is used */
    f32 baseHeight;        /* 0x2F88: of the pieces, in place of the height of the camera */
    u8 field_0x2f8c[0x4];  /* 0x2F8C: padding */
    VEC splashPos[SPLASH_MAX];  /* 0x2F90: the last places where a drop fell on the ground */
    u32 splashAttr[SPLASH_MAX]; /* 0x3080: what ground it is */
    int splashNo;          /* 0x30BC: the next one */
    /* size 0x30C0 */
};

void Par_fall_set();
void Par_fall_end();

#endif
