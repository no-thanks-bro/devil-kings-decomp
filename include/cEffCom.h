#ifndef CEFFCOM_H
#define CEFFCOM_H

#include "types.h"
#include "libdma.h"
#include "libgraph.h"
#include "libgs.h"
#include "vec.h"

struct EMI_DATA;
class cObj;
class cParts;

/* The picture lies around 2048 in the coordinates of the GS. An effect whose middle is farther out than this, or nearer to the
   camera, is not drawn. */
#define EFF_CLIP_LEFT (2048.0f - 456.0f)
#define EFF_CLIP_RIGHT (2048.0f + 456.0f)
#define EFF_CLIP_TOP (2048.0f - 312.0f)
#define EFF_CLIP_BOTTOM (2048.0f + 312.0f)
#define EFF_CLIP_NEAR 2.0f
/* The picture of the GS against the 640 by 480 dots of the television. */
#define EFF_ASPECT_X (512.0f / 640.0f)
#define EFF_ASPECT_Y (224.0f / 480.0f)

/* The packets of the effects for the GS. All but the corners is written once, when the game begins. */
struct EFF_VERTEX
{
    int rgba[4];
    int pos[4];
};

struct EFF_VERTEX_TEX
{
    VEC uv;
    int rgba[4];
    union
    {
        int pos[4];
        u64 posHalf[2]; /* the second holds the bit EFF_NO_DRAW */
    };
};

/* No triangle ends at this corner. */
#define EFF_NO_DRAW 0x800000000000L

/* What stands before the corners of a packet with a texture. */
struct EFF_PACKET_HEAD
{
    QWORD dmaTag;         /* 0x00 */
    u64 regTag[2];        /* 0x10 */
    sceGifPackAd texclut; /* 0x20 */
    sceGifPackAd zbuf;    /* 0x30 */
    sceGifPackAd clamp;   /* 0x40 */
    sceGifPackAd tex1;    /* 0x50 */
    sceGifPackAd tex0;    /* 0x60 */
    sceGifPackAd test;    /* 0x70 */
    sceGifPackAd alpha;   /* 0x80 */
    u64 polyTag[2];       /* 0x90 */
};

/* A fan of triangles around a middle. All corners but the first have the colour of the first. */
struct EFF_FAN
{
    EFF_VERTEX_TEX center;
    EFF_VERTEX_TEX first; /* 0x30 */
    struct
    {
        VEC uv;
        int pos[4];
    } edge[4];            /* 0x60: the last one closes it */
};

struct EFF_PACKET_ESP
{
    EFF_PACKET_HEAD head;
    union
    {
        EFF_VERTEX_TEX vertex[4];
        EFF_FAN fan;    /* EFF_DRAW_POLY2D_SCREEN */
    };                  /* 0xA0 */
};

/* A band with a texture: a long one, and a short one for what needs less. */
struct EFF_PACKET_SRP
{
    EFF_PACKET_HEAD head;
    EFF_VERTEX_TEX vertex[128]; /* 0xA0 */
};

struct EFF_PACKET_TND
{
    EFF_PACKET_HEAD head;
    EFF_VERTEX_TEX vertex[64]; /* 0xA0 */
};

struct EFF_PACKET_LINE
{
    QWORD dmaTag;         /* 0x00 */
    u64 regTag[2];        /* 0x10 */
    sceGifPackAd zbuf;    /* 0x20 */
    sceGifPackAd test;    /* 0x30 */
    sceGifPackAd alpha;   /* 0x40 */
    u64 polyTag[2];       /* 0x50 */
    EFF_VERTEX vertex[4]; /* 0x60 */
};

/* A packet with a texture: a band of triangles, four corners for each step. TEX0 and ALPHA are set with each picture. */
template <int GOURAUD, int VERTEX_NUM>
inline void initEffPacket(EFF_PACKET_HEAD *p)
{
    p->dmaTag.d[0] = DMATAG_END | ((sizeof(EFF_PACKET_HEAD) + VERTEX_NUM * sizeof(EFF_VERTEX_TEX)) / 16 - 1);
    p->dmaTag.d[1] = 0;
    p->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 7);
    p->regTag[1] = GIF_REGS_AD7;
    p->texclut.DATA = SCE_GS_SET_TEXCLUT(4, 0, 0);
    p->texclut.ADDR = SCE_GS_TEXCLUT;
    p->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    p->zbuf.ADDR = SCE_GS_ZBUF_1;
    p->clamp.DATA = SCE_GS_SET_CLAMP(SCE_GS_CLAMP, SCE_GS_CLAMP, 0, 0, 0, 0);
    p->clamp.ADDR = SCE_GS_CLAMP_1;
    p->tex1.DATA = SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_LINEAR, 1, 0, -200);
    p->tex1.ADDR = SCE_GS_TEX1_1;
    p->tex0.DATA = 0;
    p->tex0.ADDR = SCE_GS_TEX0_1;
    p->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    p->test.ADDR = SCE_GS_TEST_1;
    p->alpha.DATA = 0;
    p->alpha.ADDR = SCE_GS_ALPHA_1;
    p->polyTag[0] = SCE_GIF_SET_TAG(VERTEX_NUM / 4, 1, 1,
        SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, GOURAUD, 1, 0, 1, 0, 0, 0, 0), 0, 12);
    p->polyTag[1] = GIF_REGS_FT4;
}

/* The packet of a line. */
inline void initEffPacketLine(EFF_PACKET_LINE *p)
{
    p->dmaTag.d[0] = DMATAG_END | (sizeof(*p) / 16 - 1);
    p->dmaTag.d[1] = 0;
    p->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    p->regTag[1] = GIF_REGS_AD3;
    p->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    p->zbuf.ADDR = SCE_GS_ZBUF_1;
    p->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    p->test.ADDR = SCE_GS_TEST_1;
    p->alpha.DATA = 0;
    p->alpha.ADDR = SCE_GS_ALPHA_1;
    p->polyTag[0] = SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_LINESTRIP, 1, 0, 0, 1, 0, 1, 0, 0), 0, 2);
    p->polyTag[1] = GIF_REGS_F2;
}

/* The packets of one effect, one for each picture. Those without a user are in a list of cEFF_SYSTEM. */
struct EFF_ESP_3D_TAG
{
    EFF_PACKET_ESP packet[2];
    EFF_ESP_3D_TAG *prev; /* 0x300 */
    EFF_ESP_3D_TAG *next; /* 0x304 */
};

struct EFF_LINE_TAG
{
    EFF_PACKET_LINE packet[2];
    EFF_LINE_TAG *prev; /* 0x1C0 */
    EFF_LINE_TAG *next; /* 0x1C4 */
    u8 field_0x1c8[8];  /* 0x1C8: not used */
};

struct EFF_SRP_TAG
{
    EFF_PACKET_SRP packet[2];
    EFF_SRP_TAG *prev; /* 0x3140 */
    EFF_SRP_TAG *next; /* 0x3144 */
};

struct EFF_TND_TAG
{
    EFF_PACKET_TND packet[2];
    EFF_TND_TAG *prev; /* 0x1940 */
    EFF_TND_TAG *next; /* 0x1944 */
};

/* cEFF_COM::beFlg */
enum
{
    EFF_BE_USE = 0x1,
    EFF_BE_MOVE = 0x2,
    EFF_BE_DRAW = 0x4,
    EFF_BE_ANM = 0x8, /* the colour and the pictures move */
    EFF_BE_END = 0x10, /* it ends in the next frame */
    EFF_BE_DISP = EFF_BE_MOVE | EFF_BE_DRAW, /* what eff_disp() switches on and off */
    EFF_BE_DIE = 0x12  /* set by dieCk() when dieTime is over */
};

/* cEFF_COM::coreFlg */
enum
{
    EFF_CORE_PARENT = 0x1,   /* begins at parentMat, or goes with it */
    EFF_CORE_NO_ANG = 0x2,
    EFF_CORE_ANG = 0x4,      /* ang is given, in the directions of parentMat */
    EFF_CORE_PRIORITY = 0x8, /* when all places are taken, an effect without it ends */
    EFF_CORE_10 = 0x10,      /* always in the group 2 */
    EFF_CORE_FAR = 0x20,     /* the far end of a band goes with a matrix of its own */
    EFF_CORE_EVENT_MDL = 0x40, /* goes with a model of a scene: cEFF_SYSTEM::EMI_SET_EVENT_MDL */
    EFF_CORE_ID = 0x80       /* belongs to the menus and displays */
};

/* cEFF_COM::drawType */
enum
{
    EFF_DRAW_SPRITE = 0,           /* flat on the screen, not turned */
    EFF_DRAW_POLY2D = 1,           /* flat on the screen */
    EFF_DRAW_POLY3D = 2,           /* has a direction of its own */
    EFF_DRAW_LINE = 3,             /* long, from pos to size, always turned to the camera */
    EFF_DRAW_BAND = 4,
    EFF_DRAW_LINE_BAND = 5,         /* a band along one line, always turned to the camera */
    EFF_DRAW_6 = 6,                 /* handled like EFF_DRAW_BAND */
    EFF_DRAW_MODEL = 10,           /* cEFF_EFM */
    EFF_DRAW_THIN_LINE = 11,       /* cEFF_LINE */
    EFF_DRAW_POLY3D_DIV = 12,      /* in many parts; it draws nothing any more */
    EFF_DRAW_LIGHT = 13,           /* cEFF_LIGHT */
    EFF_DRAW_BLUR = 14,            /* cEFF_BLUR */
    EFF_DRAW_POLY2D_SCREEN = 17,   /* the same as 1 and 2 with the picture itself as the texture */
    EFF_DRAW_POLY3D_SCREEN = 18,
    EFF_DRAW_BAND_SCREEN = 20,      /* the same with the picture itself as the texture */
    EFF_DRAW_LINE_BAND_SCREEN = 21
};

/* What an effect does with the picture behind it: values of the register ALPHA, chosen by EMI_DATA::alphaNo. */
extern u64 alpha_tbl[19];

class cEFF_COM
{
public:
    enum
    {
        FOLLOW_ALWAYS = 0xFF /* followTime */
    };

    void dieCk();
    void eff_def_init();
    void eff_param_set(EMI_DATA *data);
    void eff_rotMatrix(MTX &out, MTX &m, VEC &angle);
    MTX *getMyMat();
    MTX *getMyMatUniq();
    MTX *getMyMatOld();
    f32 *getMyMatOldPos();
    cEFF_COM() {}
    virtual ~cEFF_COM() {}
    virtual void eff_common_member_set(u32 anmNo, u8 subGroup, cObj *obj, u16 coreFlg, u16 kind, f32 *effPos, MTX *mat, f32 *effAng,
                                       u8 group);
    int ckEffBeFlg(u32 flg) { return beFlg & flg; }
    void onEffBeFlg(u32 flg) { beFlg |= flg; }
    void offEffBeFlg(u32 flg) { beFlg &= ~flg; }
    void setRno01(u8 no0, u8 no1)
    {
        rno0 = no0;
        rno1 = no1;
        rno2 = 0;
        rno3 = 0;
    }
    void setRno0123(u8 no0, u8 no1, u8 no2, u8 no3)
    {
        rno0 = no0;
        rno1 = no1;
        rno2 = no2;
        rno3 = no3;
    }
    void setRno12(u8 no1, u8)
    {
        rno1 = no1;
        rno2 = 0;
    }
    u16 getCoreFlg() { return coreFlg; }

    u32 packetSize[2];     /* 0x000: in bytes, one for each picture; 0 = nothing to draw */
    u32 otPri[2];          /* 0x008: the place in the order of drawing, one for each picture */
    u32 no;                /* 0x010: cEFF_SYSTEM::emiTbl */
    u8 field_0x14[0xC];    /* 0x014: not used */
    VEC ang;               /* 0x020: zero when none is given */
    VEC startPos;          /* 0x030: pos when the effect begins */
    VEC spd;               /* 0x040 */
    VEC size;              /* 0x050: of a line its far end, of a band from the one edge to the other, else the angles it is turned by */
    VEC pos;               /* 0x060 */
    VEC color;             /* 0x070: red, green, blue, alpha; 0 to 255 */
    VEC colorMul;          /* 0x080: color is multiplied by it in each frame */
    MTX mat[2];            /* 0x090: one for each picture */
    u64 tex0;              /* 0x110: for the registers of the GS */
    u64 alpha;             /* 0x118 */
    f32 alphaMax;          /* 0x120: where the fading in ends */
    f32 alphaMulOut;       /* 0x124: colorMul for the alpha when fadeInTime is over */
    f32 alphaMulIn;        /* 0x128: the same until alphaMax is reached */
    f32 depthOfs;          /* 0x12C: moves it before or behind its place, on the screen */
    f32 fallSpd;           /* 0x130: added to the height */
    u16 anmNo;             /* 0x134: cEFF_SYSTEM::anmTbl */
    u16 kind;              /* 0x136: cEFF_SYSTEM::EFF_KIND */
    int beFlg;             /* 0x138: EFF_BE_DISP and others */
    u16 coreFlg;           /* 0x13C */
    u8 rno0;               /* 0x13E: the state: 0 = it begins, 1 = it runs */
    u8 rno1;               /* 0x13F */
    u8 rno2;               /* 0x140 */
    u8 rno3;               /* 0x141 */
    u8 field_0x142[0x1];   /* 0x142: not used */
    u8 group;              /* 0x143: the list of cEFF_SYSTEM it is in */
    u8 fadeInTime;         /* 0x144 */
    u8 fallWait;           /* 0x145: frames until it begins to fall */
    s16 count;             /* 0x146: frames, or the number of its block (cEFF_ESP::esp_move04) */
    EMI_DATA *data;        /* 0x148 */
    u8 moveType;           /* 0x14C */
    s8 dieTime;            /* 0x14D: the effect ends after so many frames, -1 = not asked for */
    u8 drawType;           /* 0x14E: EFF_DRAW_BAND ... */
    u8 turnAxis;           /* 0x14F: EFF_AXIS; of a flat one: which sides of the picture are changed over, 0 to 3 */
    cObj *obj;             /* 0x150 */
    MTX *parentMat;        /* 0x154: the effect goes with it */
    u8 tagReady;           /* 0x158: one bit for each picture: its packet is prepared */
    u8 subGroup;           /* 0x159: always 0 (GUESS: the name) */
    s16 life;              /* 0x15A: in frames, 0 to 999; 0 = without an end */
    /* 0x15C: virtual table */
    /* size 0x160 */
};

#endif
